# ADR-0035: Long Range (LE Coded) scanning as a separate PlatformIO env, not the default

Status: Accepted
Date: 2026-10-12
Decided by: Claude (proposed, you approved)

## Context
db-radar scans legacy advertising only; a tag on LE Coded PHY is invisible, which
[beacon_proximity.md](../beacon_proximity.md) records as a load-bearing warning. A companion tag (db-ball) can now
transmit Coded for range. esp-nimble-cpp v1.4.1 has no run-time switch: scanning goes through
`ble_gap_ext_disc()` (1M and Coded) only when `CONFIG_BT_NIMBLE_EXT_ADV` is compiled in, otherwise through
`ble_gap_disc()`. Alternatives: (a) enable it for everyone; (b) a runtime setting; (c) a separate env.

## Decision
Add `db-radar-lr`, an env that extends `db-radar` and layers `sdkconfig.lr.defaults` (`CONFIG_BT_NIMBLE_EXT_ADV=y`)
on top of `sdkconfig.defaults`. The default env, its sdkconfig and the release pipeline stay as they were. App code
adapts at compile time (`#if CONFIG_BT_NIMBLE_EXT_ADV`): lower zone and sonar floors, scan-mode diagnostics.

## Consequences
- (a) rejected: the legacy sample rate may fall when the controller splits scan time over two PHYs, memory impact is
  unmeasured, and nothing has been tested on hardware — a risk the shipped firmware should not carry.
- (b) rejected: the library offers no runtime switch; making one would mean patching it further.
- (c) costs a second build to maintain and a second binary to flash, and Long Range is not in releases or the web
  flasher. It keeps the field-verified default untouched and lets the two be A/B-compared on one tag.
- The lower zone floor (−100 dBm) applies only to the LR build. It is a margin choice, not a measurement.
- A library patch (NimBLEScan forever-duration truncation) is added to the existing patch script; it is inert in the
  default env.
- Revisit if the LR build proves as good as the default on legacy sample rate and memory: it could then replace it.

See [long_range.md](../long_range.md).
