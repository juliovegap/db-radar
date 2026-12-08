# Long Range (LE Coded PHY) scanning

**Status**: Implemented; **builds cleanly (2026-12-08), not field-tested** — written from the library and ESP-IDF
sources before it had been built. Everything marked *Unverified* below is still exactly that.
The 257-byte HCI event/transport buffers in `sdkconfig.lr.defaults` were added 2026-12-06 (see CHANGELOG.md).
**Env**: `db-radar-lr` | **Decision record**: [ADR-0035](adr/0035-long-range-as-separate-env.md)

## What it is

The default `db-radar` env scans **legacy** BLE advertising only. A tag that advertises on the **LE Coded
PHY** ("BLE Long Range", Bluetooth 5) or with extended PDUs is invisible to it (see
[beacon_proximity.md](beacon_proximity.md)). The
`db-radar-lr` env is the same firmware with extended scanning switched on, so the 1M and Coded PHYs are
both received. It is meant to be paired with a tag that transmits Coded, such as
[db-ball](https://github.com/juliovegap/db-ball) built with a `-lr` env, or a commercial beacon with its
"PHY Coded" mode enabled.

```bash
pio run -e db-radar-lr -t upload
```

The default env and its release pipeline are **unchanged**. Releases still publish only `db-radar`.

## Compatible db-ball tags

db-radar only needs the tag's MAC address, so **no db-radar code or env depends on which chip the tag uses**; what matters
is the tag's advertising type. Which db-radar env finds which db-ball build:

| db-ball env | Tag transmits | db-radar env that sees it |
|---|---|---|
| Any plain env (`db-ball`, `-xiao`, `-feather`, `-ws128`, `-xiao-nrf52840[-sense]`, `-xiao-nrf54l15[-sense]`, `-xiao-nrf54l20[-sense]`, `-xiao-mg24[-sense]`) | Legacy 1M | `db-radar` or `db-radar-lr` |
| ESP32-S3 `-lr` envs; nRF52840 and MG24 (Coded probed at boot) | Legacy and/or Coded | `db-radar-lr` for the Coded slots |
| nRF54L15 `-lr` (`db-ball-xiao-nrf54l15[-sense]-lr`) and **nRF54LM20A `-lr` (`db-ball-xiao-nrf54l20[-sense]-lr`)**, both on the patched community core | Coded extended advertising (ADV_EXT_IND on 37/38/39 + one AUX_ADV_IND, Coded S=8) | `db-radar-lr` only |

Notes for the nRF54 tags (including the new XIAO nRF54LM20A boards):

- **Address.** db-ball uses a random-static address derived from the chip, unless `addr static …` is set on the tag. Copy
  the address the tag prints (`status` on its console) into db-radar's target-beacon setting.
- **Coded needs `db-radar-lr`.** The default `db-radar` never sees these builds' Coded slots; a plain (non-`-lr`) nRF54 env
  advertises legacy only and works with either db-radar env.
- **Extended report.** The Coded advertisement is an extended advertising set (primary + one AUX packet). db-radar-lr reports it
  through `ble_gap_ext_disc()`; the callback only needs address and RSSI.
- **Status.** Both the nRF54 `-lr` tags and `db-radar-lr` itself are written from sources and have never been seen on the
  air together. The LM20A support in db-ball shares one patch with the nRF54L15 (see db-ball's `patches/nrf54-core/README.md`);
  its Coded ramp-up timing is unmeasured, so a missing AUX payload is more likely a tag-side timing problem than a
  db-radar one. For a first test, give the tag a legacy slot as well so you can tell "tag not transmitting" from "Coded not
  received".

## What changes in the build

| Where | Change |
|---|---|
| `platformio.ini` | New `[env:db-radar-lr]`, `extends = env:db-radar`, adding `board_build.cmake_extra_args = -DSDKCONFIG_DEFAULTS="sdkconfig.defaults;sdkconfig.lr.defaults"` |
| `sdkconfig.lr.defaults` | One option: `CONFIG_BT_NIMBLE_EXT_ADV=y` |
| `scripts/patch_nimble_cpp_idf5.py` | Patch 4: the extended-scan "forever" duration (below) |
| `src/hardware/connectivity/beacon_proximity.cpp` | Compile-time `#if CONFIG_BT_NIMBLE_EXT_ADV`: lower zone floor and sonar floor, scan-mode line in boot log and `beacon status` |

The env has its own generated `sdkconfig.db-radar-lr` (committed, like `sdkconfig.db-radar`) and its own `.pio/libdeps/db-radar-lr`,
so building one env never changes the other's configuration.

### Why only one sdkconfig option

ESP-IDF 5.5 on ESP32-S3 already defaults `CONFIG_BT_NIMBLE_50_FEATURE_SUPPORT=y`,
`CONFIG_BT_NIMBLE_LL_CFG_FEAT_LE_CODED_PHY=y` and `CONFIG_BT_NIMBLE_EXT_SCAN=y` (checked in the IDF v5.5
`components/bt/host/nimble/Kconfig.in` and in the existing `sdkconfig.db-radar`). So the host and controller
can already receive Coded. What is missing is `CONFIG_BT_NIMBLE_EXT_ADV`, which esp-nimble-cpp v1.4.1 uses as
its **only** switch between `ble_gap_disc()` and `ble_gap_ext_disc()`. The name is misleading (it is about
advertising) but that is how the library is wired. No application code that talks to NimBLE changes:
`NimBLEAdvertisedDeviceCallbacks::onResult()` is the same in both modes.

### How `SDKCONFIG_DEFAULTS` is passed

PlatformIO's ESP-IDF builder (platform-espressif32 v6.12.0, `builder/frameworks/espidf.py`) forwards
`board_build.cmake_extra_args` to CMake. Setting `SDKCONFIG_DEFAULTS` replaces IDF's own lookup of
`sdkconfig.defaults`, so both files are listed. *Unverified:* that the relative paths resolve against the
project directory in your IDF version — if the build reports that the file is missing, use absolute paths.

**After editing either defaults file, delete `sdkconfig.db-radar-lr` and rebuild.** PlatformIO only compares
`sdkconfig.defaults`'s timestamp, not `sdkconfig.lr.defaults`'s, and never regenerates a stale sdkconfig on its
own (same rule as in [CLAUDE.md](../CLAUDE.md)).

## Behaviour in the Long Range build

- **Scan**: `NimBLEScan::start()` calls `ble_gap_ext_disc()` with the **same** parameters for the 1M and the Coded
  PHY: passive, 100 ms window / 100 ms interval, duplicate filter off. Reports arrive in the existing callback;
  the address filter and EMA logic are untouched.
- **Zones**: the lowest boundary moves from −90 to **−100 dBm** (`ZONE_VERY_FAR_THRESHOLD`), and the sonar's slowest
  tempo from −90 to −100 dBm (`SONAR_RSSI_FAR_DBM`). Coded S=8 receives to roughly −103 dBm against roughly −95 dBm
  for 1M, so without this a Coded-only signal between −90 and −100 dBm would still read OUT_OF_RANGE. The other
  boundaries (−65/−75/−85) are unchanged. The ring still maps −90…−65 dBm to its width, so VERY_FAR in this build is
  drawn at the minimum ring width. The −100 figure is a **margin choice, not a measurement**.
- **Diagnostics**: the boot log and `beacon status` print `Scan mode: extended — 1M + LE Coded PHY (Long Range build)`
  or `legacy only …`. The legacy build now also says, in `beacon status`, that Coded tags are invisible to it.

### Patch 4: the 524-second scan

`NimBLEScan::start(0, …)` turns "forever" into `BLE_HS_FOREVER` (`INT32_MAX`) and, in the extended branch, passes
`duration/10` to `ble_gap_ext_disc()`, whose duration is a **`uint16_t` in 10 ms units**. `INT32_MAX/10 = 214748364`
truncates to `0xCCCC` = 52428 units, so the "continuous" scan would stop after about **524 s (8.7 min)**.
`beacon_proximity::update()` restarts a stopped scan, so it would have shown up only as a periodic gap in the
feed, which is why it needs fixing rather than relying on the restart. The patch passes `0` (scan until stopped) for
`BLE_HS_FOREVER`. It was applied and re-applied (idempotent) against a clone of esp-nimble-cpp v1.4.1 while writing
this. Finite durations such as the 3 s `beacon scan` are unchanged.

## What is unverified

1. **No build, no hardware.** Not compiled with the real toolchain, not run on a board. The code change is small
   and conditional, but treat the first `pio run -e db-radar-lr` as the first test.
2. **Legacy sample rate may drop.** With both PHYs requested, the controller has to share scan time between 1M and
   Coded. A 100 %-duty window per PHY cannot both be honoured, so the rate at which legacy advertisements are
   received is expected to fall, possibly by about half. Not measured. Compare `beacon status`'s sample rate between
   `db-radar` and `db-radar-lr` with the same tag before relying on it. This is the main reason the LR build is not
   the default.
3. **PHY of a given report is not exposed.** esp-nimble-cpp creates one `NimBLEAdvertisedDevice` per address and set
   ID and records its legacy/PHY flags only when it is first created, so a tag sending both legacy and Coded under
   one address cannot be split into two counters in this code. The status line therefore reports the scan mode, not
   a per-PHY count. Judge range from RSSI and distance.
4. **Extended advertising reports** may arrive in more than one piece (an `ADV_EXT_IND` and its auxiliary packet); the
   callback only needs address and RSSI, so this is not expected to matter, but it was not observed.
5. **SRAM and PSRAM.** Host allocations go to PSRAM (`CONFIG_BT_NIMBLE_MEM_ALLOC_MODE_EXTERNAL=y`) and the controller
   already includes BLE 5, so the cost is expected to be small. It was **not measured**; check `memory stats` on a board.
6. **Range.** No Coded range test was made. Range depends on both ends and the antenna. The beacon's TX power and
   Coded S=2/S=8 coding are decided by the tag, not by this firmware.
7. **Zone calibration.** Beacon measured power and the path-loss exponent were calibrated on the legacy PHY.
   RSSI-to-distance on Coded at very low signal is less certain.
8. **Regulation.** The EU limit at 2.4 GHz is 20 dBm EIRP; a tag with +9 dBm and an external antenna must stay
   below it. That is the tag's responsibility.

## Troubleshooting

| Symptom | Likely cause |
|---|---|
| Boot log says `Scan mode: legacy only` | You flashed `db-radar`, not `db-radar-lr` |
| LR build, tag set to Coded, still `0 matched target` | Wrong MAC, tag not advertising, or tag advertising Coded only from a device that does not repeat a legacy PDU; check the tag's address in `beacon status` |
| Sample rate lower than on `db-radar` | Expected side effect of scanning two PHYs (point 2 above) |
| CMake cannot find `sdkconfig.lr.defaults` | Use absolute paths in `board_build.cmake_extra_args`, or run from the project directory |
| Config change ignored | Delete `sdkconfig.db-radar-lr` and rebuild |
