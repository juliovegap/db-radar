# Bill of Materials

Parts for the **round build**: the Waveshare ESP32-S3-Touch-LCD-2.1 in the 3D-printed
[Dragon Ball Radar enclosure](https://makerworld.com/en/models/2776400-dragon-ball-radar). Wiring and
build order are in [`assembly.md`](assembly.md).

**Sources.** The part list, fastener counts and print profile come from the model's own 3MF
(description and slicer settings, file dated 2026-05-09). GPS module details come from
[`bh880_module.md`](bh880_module.md); board connectors come from the
[Waveshare documentation](https://docs.waveshare.com/ESP32-S3-Touch-LCD-2.1). Items that are
inferred rather than stated by one of those sources are marked *(inferred)*.

The flat rectangular-display variant (320×240) is **not** covered here: no enclosure or parts list
exists for it yet.

---

## Electronics

| Part | Qty | Notes |
|---|---|---|
| Waveshare ESP32-S3-Touch-LCD-2.1, **flat touch panel** (SKU 28169) | 1 | The enclosure only fits the flat-panel version. The curved 2.5D panel (SKU 30697) is listed as "coming soon" by the model's author |
| Beitian BH-880 GPS + compass (B1301N + QMC5883L) | 1 | 28×28×11 mm, 3.6–5.5 V supply. The BE-881, BN-880 and LC76G are supported by the firmware, but the enclosure was designed around the BH-880 — see [GPS Module Options](../README.md#gps-module-options) |
| MakerHawk 3.7 V 1500 mAh LiPo | 1 | The enclosure's battery space is **49 × 40 mm**; check the thickness of any other cell before substituting |
| 3.3 V → 5 V boost converter | 1 | Powers the BH-880 from the board's 3.3 V rail. The exact module is not specified by the model's author |
| PBS-110 round push button | 1 | The author reports that units from different sellers feel noticeably different (AliExpress one more responsive than the Amazon one) |
| SH1.0 12-pin connector + pre-crimped wires | 1 | Mates with the board's 12-pin header. The connector supplied with the board works; a spare set is recommended. Confirm "SH1.0" and "12 pin" when buying |
| MX1.25 6-pin connector + pre-crimped wires | 1 | For the BH-880. The one supplied with the module works; a spare set is recommended. Confirm "MX1.25" and "6 pin" |
| microSD card | 0–1 | Optional. Used for dev-mode logs; GPX files live in on-board flash |

The board already includes the display, CST820 touch controller, PCF85063 RTC, QMI8658 IMU,
TCA9554 I/O expander, buzzer, SD slot and battery charger — nothing else needs buying for those.

## Fasteners

| Fastener | Qty | Use |
|---|---|---|
| M2 × 12 mm | 4 | Secure the board to the enclosure |
| M2 × 10 mm | 7 | Close the enclosure |
| M2 × 5 mm | 2 | Sliding switch mechanism |
| M1.4 × 5 mm | 4 | Secure the GPS module and the boost converter |

17 screws in total. No threaded inserts are listed; the screws go straight into the printed plastic.

Optional stand: 2 × M2 × 4 mm (the stand is not part of the main 3MF).

---

## Printed parts

The 3MF contains **8 objects** on two plates, sliced for a Bambu Lab X1 Carbon (0.4 mm nozzle,
0.20 mm layers, 2 walls, 15 % grid infill). The author's parts list says "7 parts"; which one that
count excludes is not stated. Object names in the file are generic (`radar-SOLID-1` … `-8`), so the
role column below is *(inferred)* from each object's size, position in the author's assembly and mesh
shape. Sizes are bounding boxes in mm.

| Object | Plate | Size (x · y · z) | Material and orientation | Role *(inferred)* |
|---|---|---|---|---|
| SOLID-4 | 1 | 97.0 × 91.4 × 11.0 | White ABS, tree supports, upright | Rear base: four large posts for the board and several small posts around the rim |
| SOLID-5 | 1 | 97.0 × 91.4 × 12.8 | White ABS, tree supports, printed upside down | Front bezel with a round opening for the display; overlaps the base by 1.8 mm |
| SOLID-1 | 1 | 13.3 × 18.0 × 18.0 | White ABS, tree supports, printed standing on end | Push-button housing on the top edge (the knob in the author's photos) |
| SOLID-7 | 2 | 36 × 28 × 2 | Orange PLA | Flat plate as wide (28 mm) as the BH-880: GPS mount |
| SOLID-6 | 2 | 17 × 17 × 2 | Orange PLA, printed upside down | Small bracket, candidate for the boost converter |
| SOLID-2 | 2 | 7.2 × 16 × 15.2 | Orange PLA, rotated 90° | Sliding switch mechanism, edge opposite the button |
| SOLID-3 | 2 | 10 × 29 × 3.7 | Orange PLA | Slider of the same mechanism |
| SOLID-8 | 2 | 17.2 × 4.65 × 2.9 | Orange PLA, printed upside down | Small part near the rim; role not identified |

**Print profile in the 3MF.** Plate 1 (white parts) uses Generic ABS at 270 °C nozzle / 90 °C bed on a
high-temperature plate. Plate 2 (small parts) uses Bambu PLA Basic at 220 °C nozzle / 55 °C bed. Each
plate uses a single filament. This differs from the README's 3D Enclosure section (PLA or PETG, 20 %
infill); use whichever material you can print reliably, and note that PETG for the white parts is an
untested alternative to the author's ABS.

The author's photos also show a red curved piece on the lower edge of the bezel; it cannot be matched
to any of the eight objects in this file.

---

## Not yet verified

- Exact module and rating of the boost converter.
- Polarity of the board's MX1.25 battery connector (not stated by Waveshare or in this repository).
- Function of SOLID-2, -3, -6, -7 and -8, and the 8-objects-versus-7-parts discrepancy.

---

Licensed under [CC BY-NC-SA 4.0](../LICENSE).
