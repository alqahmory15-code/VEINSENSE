# VeinSense

A smart training hand for injection practice. A silicone hand has a sensor inside and a marked square on the arm: when a needle enters the right spot, a green LED lights up at once. Anywhere else, nothing happens.

Built as a working prototype for the University Project Exhibition at Innovation University.

## What is in this repository

- `VeinSense.pptx` - the project presentation, 11 slides. This is the primary file.
- `VeinSense-motion.mp4` - a 45-second video of the presentation with its motion running.
- `veinsense.ino` - the Arduino sketch for the prototype: reads the injection sites, lights the green LED on the marked site, the red LED and the buzzer on a wrong site, and counts the score.

## The problem

Nursing and medical students practise injections on each other, or on models that give no feedback. There is no safe way for a student to check that the spot is right, so they learn by trial and error, or move to a real patient without being sure.

## The idea

A silicone training hand with a sensor inside, wired to a marked injection area on the arm. A needle in the marked area lights the green LED. The prototype also carries a red LED.

## How it works

1. The student inserts the needle inside the marked square on the arm.
2. The sensor detects the needle in the correct spot.
3. The green LED lights up. Anywhere else, nothing happens.

## Components

Arduino, sensor, green LED, red LED, breadboard, silicone hand, and an acrylic case for the board.

## The code (`veinsense.ino`)

Written for an **Arduino Uno**. An **Arduino Nano works the same**, with the same pin numbers.

Each injection site has one input. The sketch reads that input as a switch that closes when the needle touches the site, so the pin goes LOW. The sensor in the physical prototype does the same job.

How it works, step by step:

1. **Pins at the top.** `SITE_PIN` holds the three site inputs (2, 3, 4), `SITE_GREEN_PIN` holds the three green LEDs (5, 6, 7), and `RED_LED_PIN` (8) and `BUZZER_PIN` (9) are the wrong-answer feedback. Every pin is a named constant, so moving a wire means changing one line.
2. **`CORRECT_SITE` says which site is the marked one.** It is `0`, the first site. Set it to `1` or `2` to make another site the correct one.
3. **`setup()` runs once.** It sets the site pins as inputs with the Arduino's built-in pull-up resistor (so a pressed switch pulls the pin to ground, and no extra resistor is needed), sets the LEDs and the buzzer as outputs and switches them off, starts the Serial monitor at 9600, and prints which site is marked.
4. **`loop()` runs forever.** It walks the three sites in a `for` loop and asks `siteTouched(i)` about each one.
5. **`siteTouched(i)`** reads the pin. `LOW` means the needle is touching that site.
6. **`testSite(i)`** is the decision. If the site is `CORRECT_SITE`, it adds one to the correct score and lights that site's green LED for 0.7 seconds. Otherwise it adds one to the wrong score, lights the red LED and sounds the buzzer for 0.7 seconds.
7. **After every answer** it prints the site number, the result, and the score (correct / wrong) to the Serial monitor.
8. **One touch counts once.** After an answer, a small `while` loop waits until the needle moves away from the site before checking again.

## Wiring (Arduino Uno / Nano)

| Arduino pin | Connects to | Note |
| --- | --- | --- |
| 2 | Site 1 input (contact switch under the marked square) | other leg to GND |
| 3 | Site 2 input | other leg to GND |
| 4 | Site 3 input | other leg to GND |
| 5 | 220 ohm resistor, then green LED for site 1, then GND | lights when site 1 is correct |
| 6 | 220 ohm resistor, then green LED for site 2, then GND | lights when site 2 is correct |
| 7 | 220 ohm resistor, then green LED for site 3, then GND | lights when site 3 is correct |
| 8 | 220 ohm resistor, then red LED, then GND | lights on a wrong site |
| 9 | Buzzer positive leg | buzzer negative leg to GND |
| GND | Common ground | for the switches, the LEDs and the buzzer |

## Team

- ENG Mohamed Hamdy Mohamed Ahmed (26030054) - developer
- ENG Yostos Raouf Hosney (26030186)
- ENG Mohamed Sharaf Ismail Ismail (26030003)
- ENG Mohamed Reda Elsayed Mohamed (26030206)
- ENG Mohamed Salah Elsyd (26030313)

Innovation University, Faculty of Computers and Information Technology.
