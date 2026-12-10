<p align="center">
  <img src="images/modulino_hat.webp" alt="Cartoon figure wearing the Arduino Modulino Hat" width="400">
</p>

# Arduino Modulino Hat: Maker Faire Shenzhen 2026

A wearable hat built on an **Arduino Nano R4** and **Modulino** modules. Three LED matrices across the front show the temperature, a light wave, scrolling Chinese greetings, and Makey, the Maker Faire robot, who walks between the matrices and says hi.

This is the `jcarolinares/maker-faire-shenzhen-26` edition of the hat.

## Hardware

| Part | Role |
|---|---|
| Arduino Nano R4 | Runs the sketch |
| 3 × Modulino LED Matrix (12×8) | The display. Left: default address, middle: `0x40`, right: `0x41` |
| Modulino Buttons | Buttons A, B and C select what the hat shows |
| Modulino Thermo | Temperature on the left matrix |
| Modulino Light | Its infrared reading drives the light wave on the right matrix |
| Modulino Vibro | Vibration pulses so you can feel button presses |
| Modulino Buzzer | A short beep on each button press |

All modules connect over the Qwiic / I²C bus. Order the matrices left to right as above, because the scrolling text and Makey's walk run across them in that order.

## Using the hat

When you power it on, the hat vibrates **3 times** and starts in the default mode.

Each button press gives a beep and some vibration pulses, so you know it registered without looking at the display (the hat is on your head):

| Button | Beep | Vibration | Mode |
|---|---|---|---|
| **A** | low (880 Hz) | 1 pulse | Default |
| **B** | mid (1320 Hz) | 2 pulses | Greeting scroll |
| **C** | high (1760 Hz) | 3 pulses | Makey |

### A: Default

| Left matrix | Middle matrix | Right matrix |
|---|---|---|
| Temperature in °C (0–50), updated every 2 s | Arduino ∞ logo | Light wave. The higher the infrared light, the taller the wave |

Press A at any time to come back here.

### B: Greeting scroll

Two messages scroll across all three matrices, taking turns:

1. **来打个招呼！** ("Come to say hi!")
2. **ARDUINO ♥ 深圳制汇节** ("Arduino loves Maker Faire Shenzhen")

Pressing B always starts with message 1. The Chinese characters are hand-drawn 8×8 glyphs, so they're simplified to fit the matrix.

### C: Makey

Makey, the Maker Faire robot, appears on the middle matrix and comes to life. Every 2.5–6 seconds it does something at random:

| Action | Chance | What you see |
|---|---|---|
| Blink | 30% | Eyes close briefly |
| Wave | 30% | Right arm waves back and forth |
| Walk | 30% | Walks to one of the other matrices, legs striding |
| Cheer | 10% | Both arms up, bouncing |

The two matrices Makey is not standing on show **你好** ("Hello"). Every 6 seconds, **深圳制汇节** (Maker Faire Shenzhen) scrolls across them. They go dark while Makey walks and come back when it arrives.

Modes B and C use all three matrices, so the temperature and the light wave pause until you press A.

## Uploading the sketch

Required libraries: **Arduino_Modulino** and **ArduinoGraphics**, from the Library Manager. Board package: **Arduino UNO R4 Boards** (`arduino:renesas_uno`), which includes the Nano R4.

With [arduino-cli](https://arduino.github.io/arduino-cli/), from the `arduino_modulino_hat/` folder:

```bash
arduino-cli compile -b arduino:renesas_uno:nanor4 --upload -p /dev/ttyACM0 .
```

You can also open `arduino_modulino_hat/arduino_modulino_hat.ino` in the Arduino IDE, select **Arduino Nano R4**, and upload.

## Customising

All the settings are near the top of `arduino_modulino_hat.ino`:

| What | Where |
|---|---|
| Makey's body: an "M" or solid | `#define MAKEY_WITH_M` (1 = M, 0 = solid) |
| Makey's poses | `MAKEY_STAND`, `MAKEY_BLINK`, `MAKEY_STRIDE`, `MAKEY_WAVE_A/B`, `MAKEY_CHEER`. Each comment shows the pixel art |
| Odds and timing of Makey's actions | `makeyStartAction()` and `makeyUpdate()` |
| Time between 深圳制汇节 passes in mode C | `SIDE_HELLO_MS` |
| Greeting messages | `MESSAGE_COLS` (message 1), `LOVES_WORD`, `GLYPH_HEART`, `SHENZHEN_COLS` (message 2) |
| Scroll / animation speed | `scrollSpeed` (ms per step) |
| Beep pitch and length | `BEEP_A_HZ`, `BEEP_B_HZ`, `BEEP_C_HZ`, `BEEP_MS` |
| Number of vibration pulses at power-on | `STARTUP_VIBRATIONS` |

Bitmaps use one byte per column, left to right, with bit 0 as the top row. The ASCII art in the comments next to each array shows what it looks like.

## Other editions

Each event has its own branch:

- `jcarolinares/junction26`: Junction 2026
- `jcarolinares/vietnamwintershool`: Winter Bootcamp 2026, Physical Edge AI (Qualcomm / Arduino / FPT logo spin)
- `jcarolinares/maker-faire-shenzhen-26`: this one
