# Assembly Instructions

Wiring, solder joints and build order for the round build (Waveshare ESP32-S3-Touch-LCD-2.1 in the
[Dragon Ball Radar enclosure](https://makerworld.com/en/models/2776400-dragon-ball-radar)). Parts and
fastener counts are in [`bom.md`](bom.md).

**What is verified and what is not.** Pin numbers on the GPS side, the I2C/UART GPIOs and the board's
12-pin header come from this repository's code and the
[Waveshare documentation](https://docs.waveshare.com/ESP32-S3-Touch-LCD-2.1). The assembly *order* is
a synthesis of [`manual.md`](manual.md#building-one) and the part positions in the model's 3MF; the
model's author has not published a step-by-step guide yet. Anything inferred is marked *(inferred)*,
and the open items are collected in [Not yet verified](#not-yet-verified).

---

## 1. Wiring

Everything external connects through the board's **12-pin header** and its **battery connector**. The
display, touch, RTC, IMU, buzzer and SD slot are already on the board.

### 1.1 Board 12-pin header

Waveshare lists the header's signals in the order below **without pin numbers**. The numbers here
follow that listed order; confirm the direction against the silkscreen before crimping.

| # | Signal | GPIO | Use in this build |
|---|---|---|---|
| 1 | GND | — | Common ground |
| 2 | VBus (5 V) | — | Not used. 5 V is only present while USB is connected, which is why the GPS gets a boost converter |
| 3 | D− | 19 | USB — leave alone |
| 4 | D+ | 20 | USB — leave alone |
| 5 | GND | — | Alternate ground |
| 6 | 3V3 | — | Boost converter input |
| 7 | SCL | 7 | BH-880 SCL |
| 8 | SDA | 15 | BH-880 SDA |
| 9 | TXD | 43 | BH-880 RX (ESP32 TX) |
| 10 | RXD | 44 | BH-880 TX (ESP32 RX) |
| 11 | NC | — | Free |
| 12 | IO0 | 0 | Push button to GND *(inferred, see 1.4)* |

Seven wires are needed in the 12-pin connector: GND (#1 or #5), 3V3 (#6), SCL (#7), SDA (#8),
TXD (#9), RXD (#10) and IO0 (#12).

### 1.2 BH-880 connector (MX1.25, 6-pin)

From [`bh880_module.md`](bh880_module.md#wiring):

| Module pin | Label | Connects to |
|---|---|---|
| 1 | D (SDA) | Header #8 (GPIO 15) |
| 2 | G (GND) | Ground |
| 3 | T (TX) | Header #10 (GPIO 44, ESP32 RX) |
| 4 | R (RX) | Header #9 (GPIO 43, ESP32 TX) |
| 5 | V (VCC) | **Boost converter 5 V output** |
| 6 | C (SCL) | Header #7 (GPIO 7) |

The GPS talks UART at 115200 baud; the compass shares the board's I2C bus (SDA 15, SCL 7). The
BE-881 and BN-880 use the same SDA and SCL pins. The LC76G (GPS only) does not use pins 1 and 6.

### 1.3 Boost converter

The BH-880 needs 3.6–5.5 V and draws about 20 mA. The boost converter takes 3.3 V from the board and
supplies 5 V to module pin 5. The board's regulator is rated for 800 mA, so the load is small.

### 1.4 Push button

The firmware reads the user button on **GPIO 0** (also the board's BOOT button) with the board's
pull-up. Wiring the PBS-110 between IO0 (#12) and ground is therefore the natural connection, but the
model's author does not state it *(inferred)*. Gestures, per the model's description: single press
zooms in, double press zooms out, 2 s hold opens Settings, 4 s hold enters standby.

Do not hold the button while powering on unless you want to flash firmware: GPIO 0 low at reset
enters the ROM bootloader. The firmware adds a boot-time safety delay before it starts reading the
button.

```
Board 12-pin header            Boost converter        BH-880 (MX1.25, 6-pin)
  3V3  (#6)  ───────────────►  VIN        VOUT  ───►  V  (5)
  GND  (#1/#5) ─────────────►  GND        GND   ───►  G  (2)
  SDA  (#8, GPIO15) ───────────────────────────────►  D  (1)
  SCL  (#7, GPIO7)  ───────────────────────────────►  C  (6)
  RXD  (#10, GPIO44) ◄──────────────────────────────  T  (3)
  TXD  (#9, GPIO43)  ───────────────────────────────►  R  (4)
  IO0  (#12) ──[ PBS-110 ]── GND

Battery: MX1.25 2-pin connector on the board (check polarity, see 2)
```

---

## 2. Solder joints and connectors

Only three places need soldering: the boost converter's input, its output, and the push button.
Everything else uses connectors or pre-crimped wires.

| Joint | Type | Detail |
|---|---|---|
| Board → SH1.0 12-pin harness | Crimped, no solder | 7 wires, see 1.1 |
| Boost converter, input | Solder | VIN to 3V3 (#6), GND to #1 or #5. The wires can be spliced into the harness or run to the connector |
| Boost converter, output | Solder | VOUT to pin 5 and GND to pin 2 of the MX1.25 harness. **Measure 5 V at the output before plugging in the GPS** (the BH-880 accepts 3.6–5.5 V) |
| BH-880 → MX1.25 6-pin harness | Connector | 6 wires; the connector supplied with the module works |
| Push button PBS-110 | Solder to its two terminals | One wire to IO0 (#12), the other to ground *(inferred)* |
| Battery → board | MX1.25 2-pin | **Check polarity against the board's silkscreen.** Neither Waveshare nor this repository documents it |
| Board battery switch | On the board | Must be ON to run from battery; when OFF the battery only charges. The sliding mechanism in the enclosure is what reaches it *(inferred)* |

General practice, not specific to this project: tin the wires before soldering, leave slack so
nothing pulls on a joint when the case closes, and check with a multimeter that there is no short
between 3V3, 5 V and ground before connecting the battery.

---

## 3. Assembly order

The eight steps of [`manual.md`](manual.md#building-one) are expanded here with the part positions
from the 3MF. Steps 3–5 are a deduction: the manual installs the battery after the board, but the
battery recess sits under the board, so a dry fit decides the real order.

1. **Print.** Plate 1 (base, bezel, button housing) in ABS with supports; plate 2 (five small parts)
   in PLA. See [Printed parts](bom.md#printed-parts). Dry-fit the base and bezel before installing
   anything; they overlap by 1.8 mm.
2. **Prepare the harnesses.** 7 wires in the SH1.0 12-pin connector, 6 in the MX1.25 6-pin connector.
   Solder the boost converter and the push button (section 2). Measure 5 V at the boost output.
3. **Fix the GPS and the boost converter** with the four M1.4 × 5 screws on their PLA brackets
   (SOLID-7 for the GPS, SOLID-6 for the boost converter *(inferred)*). Both sit on the negative-y
   side of the base in the author's assembly.
4. **Mount the sliding switch mechanism** (SOLID-2 and SOLID-3 *(inferred)*) with two M2 × 5 screws, on
   the edge opposite the button and lined up with the board's battery switch.
5. **Place the LiPo** in its 49 × 40 mm recess under the board. If the board blocks access once
   screwed down, place the battery **before** the board and leave the MX1.25 connector within reach.
6. **Screw the board** to the four large posts of the base with four M2 × 12 screws: display facing
   up, USB-C lined up with its cutout.
7. **Connect** the 12-pin harness, the GPS harness and the battery, then run the bench test below with
   the case still open.
8. **Fit the button housing** (SOLID-1) on the top edge, dress the wires so none is pinched, and close
   the bezel with the seven M2 × 10 screws around the rim.
9. **Optional:** attach the stand with two M2 × 4 screws.

---

## 4. Bench test

Run these over the serial console (command reference in [`serial_commands.md`](serial_commands.md))
before closing the case.

| # | Check | Command | Expected |
|---|---|---|---|
| 1 | Power and charging | — | LED1 is on while charging over USB and off when full; battery switch ON to run from the cell |
| 2 | I2C bus | `diag i2c` | 0x15 touch, 0x20 expander, 0x51 RTC, 0x6A or 0x6B IMU, plus 0x0D compass for the BH-880 (0x2C on the BE-881, 0x1E on the BN-880) |
| 3 | GPS wiring | `gps ping` | Replies without needing a fix. If it fails, check module TX → GPIO 44 and module RX → GPIO 43 |
| 4 | Module type | `gps module` | Shows the pinned module; change it with `gps module set bh880` |
| 5 | Satellite fix | `gps status` | "Waiting for fix..." until lock; a cold start outdoors takes around 30 s |
| 6 | Battery | `battery status` | Voltage and percentage that agree with a multimeter (see [`battery_monitoring.md`](battery_monitoring.md)) |
| 7 | Button | Use it | Single, double, 2 s and 4 s presses behave as in 1.4 |
| 8 | Compass | Heading-Up mode | The radar turns as you turn. **Recalibrate after closing the case**, see [`compass.md`](compass.md) |

If the boot log says `Check BE-881 I2C wiring (SDA=15, SCL=7)` or the BN-880 equivalent, the fault is
in the SCL/SDA wires (module pins 1 and 6). More fixes: [`troubleshooting.md`](troubleshooting.md).

---

## Not yet verified

- Numbering direction of the board's 12-pin header (Waveshare gives no pin numbers).
- Battery connector polarity.
- That the push button is meant to go to IO0 and ground.
- Function of the small PLA parts SOLID-2, -3, -6, -7 and -8, and the red piece visible in the
  author's photos.
- Boost converter model.
- Whether the battery can be placed after the board is screwed down.

---

Licensed under [CC BY-NC-SA 4.0](../LICENSE).
