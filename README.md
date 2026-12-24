<p align="center">
  <img src="images/modulino_hat_christmas.webp" alt="Cartoon figure wearing the red Arduino Modulino Hat next to a Christmas tree in the snow" width="500">
</p>

# Arduino Modulino Hat: Red Christmas Hat 🎄

A wearable hat built on an **Arduino Nano R4** and **Modulino** modules. Three LED matrices across the front show the temperature, a light wave, scrolling Christmas messages in several languages, and Christmas animations that travel from matrix to matrix while the buzzer plays carols.

This is the `red-christmas-hat` edition of the hat. The animations and carols come from the [Smart Christmas Tree with the Arduino UNO Q](https://github.com/jcarolinares/Christmas-Tree-Arduino-UNO-Q), adapted from its 15 matrices to the 3 on the hat.

## Hardware

| Part | Role |
|---|---|
| Arduino Nano R4 | Runs the sketch |
| 3 × Modulino LED Matrix (12×8) | The display. Left: default address, middle: `0x40`, right: `0x41` |
| Modulino Buttons | Buttons A, B and C select what the hat shows |
| Modulino Thermo | Temperature on the left matrix |
| Modulino Light | Its infrared reading drives the light wave on the right matrix |
| Modulino Vibro | Vibration pulses so you can feel button presses |
| Modulino Buzzer | Button beeps and Christmas carols |

All modules connect over the Qwiic / I²C bus. Order the matrices left to right as above, because the messages and the travelling animations run across them in that order.

## Using the hat

When you power it on, the hat vibrates **3 times** and starts in the classic mode.

| Button | Press | Hold (0.7 s) |
|---|---|---|
| **A** | Classic: temperature, logo and light wave | |
| **B** | Christmas messages. Press again to skip to the next one | |
| **C** | Random animations. Press again for another one | Random animations with a random carol |

A press gives a beep (low for A, mid for B, high for C) and 1, 2 or 3 vibration pulses. Holding C vibrates 3 times and starts the carol instead of the beep. The carol plays once and the animations carry on; any button press stops it.

### A: Classic

| Left matrix | Middle matrix | Right matrix |
|---|---|---|
| Temperature in °C (0–50), updated every 2 s | Arduino ∞ logo | Light wave. The higher the infrared light, the taller the wave |

### B: Christmas messages

They scroll across the three matrices in random order, each followed by a small picture. All of them show once before any repeats.

Between one message and the next, the hat waits a random time from 10 seconds to 2 minutes while a few stars blink and snow falls slowly. Press B to bring the next message right away.

- **Feliz Navidad** (a tree)
- **Con mi burrito sabanero voy camino de Belén** (a donkey)
- **Deja algo de turrón** (a gift)
- **Próspero año nuevo** (a star)
- **Tuki Tuki Tuki Tuki** (a bell)
- **Bienvenida Lola** (a heart)
- **Hay tiempo para comer** (a gingerbread man)
- **Beben y beben y vuelven a beber** (a fish)
- **Buon natale a tutti** (Santa's face)
- **Joyeux noël** (a snowman)
- **圣诞快乐**, "Merry Christmas" in Chinese (candles)
- **Hala Madrid** (a tree ball)
- **Bebé a bordo** (a pram)
- **Feliz 2027** (fireworks)
- **Aupa Deportivo Guadalajara** (a tree ball)

### C: Christmas animations

Each show is picked at random, and is one of these two kinds:

- **A scene across the three matrices:** Santa's sleigh ride, the donkey's journey to Belén, the Three Wise Kings, the star of wonder, a snowy village, a snowstorm, a garland or twinkling lights.
- **Three different small animations, one on each matrix,** out of 21: tree ball, baubles, Santa flying, snowflake, snowfall, house, tree, star, bell, candy cane, gift, snowman, candles, stocking, reindeer, gingerbread man, string of lights, Santa's face, "Ho ho ho!", fireplace and donkey.

### Carols

Jingle Bells, Silent Night, We Wish You a Merry Christmas, Deck the Halls, O Christmas Tree, Joy to the World, O Come All Ye Faithful and Carol of the Bells.

## Uploading the sketch

Required libraries: **Arduino_Modulino** and **ArduinoGraphics**, from the Library Manager. Board package: **Arduino UNO R4 Boards** (`arduino:renesas_uno`), which includes the Nano R4.

With [arduino-cli](https://arduino.github.io/arduino-cli/), from the `arduino_modulino_hat/` folder:

```bash
arduino-cli compile -b arduino:renesas_uno:nanor4 --upload -p /dev/ttyACM0 .
```

You can also open `arduino_modulino_hat/arduino_modulino_hat.ino` in the Arduino IDE, select **Arduino Nano R4**, and upload.

## Customising

| What | Where |
|---|---|
| Messages and their pictures | `MESSAGES` in `christmas_messages.h`. Plain text: ñ, accents, ¡! and ¿? work. Each Chinese character needs its drawing in `CHINESE` |
| Animations | `christmas_animations.h`. Add a function and list it in `TILES` (one matrix) or `SCENES` (all three) |
| Length of each show | `TILE_FRAMES`, and the frame count next to each scene in `SCENES` (10 frames = 1 s) |
| Carols | `CAROLS` in `christmas_carols.h`, written as notes (`E5:2` = E, octave 5, 2 beats) |
| Wait between messages | `MESSAGE_WAIT_MIN_MS` and `MESSAGE_WAIT_MAX_MS` in the `.ino` |
| Amount of snow between messages | `QUIET_FLAKES` in `christmas_messages.h` |
| Message speed | `scrollSpeed` in the `.ino` (ms per column) |
| How long a long press is | `LONG_PRESS_MS` in the `.ino` |
| Beep pitch and length | `BEEP_A_HZ`, `BEEP_B_HZ`, `BEEP_C_HZ`, `BEEP_MS` in the `.ino` |
| Number of vibration pulses at power-on | `STARTUP_VIBRATIONS` in the `.ino` |

## Other editions

Each event has its own branch:

- `jcarolinares/junction26`: Junction 2026
- `jcarolinares/vietnamwintershool`: Winter Bootcamp 2026, Physical Edge AI (Qualcomm / Arduino / FPT logo spin)
- `jcarolinares/maker-faire-shenzhen-26`: Maker Faire Shenzhen 2026
- `red-christmas-hat`: this one

## Credits

Animations and carols from the [Smart Christmas Tree](https://github.com/jcarolinares/Christmas-Tree-Arduino-UNO-Q) by Julián Caro Linares, licensed under CC BY-SA 4.0. The carols are traditional melodies in the public domain.
