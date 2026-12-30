# LG128649 128x64 LCD with Digispark ATtiny85

This repository contains an Arduino sketch for testing an **LG128649 128x64
LCD module** with a **Digispark ATtiny85**. The module PCB is also marked
`LP60A`. The sketch sends commands and display data over a three-wire serial
interface; its command framing is consistent with an ST7920-compatible
controller, although the exact controller is not confirmed.

## Signal connections

| LCD header pin | Signal | Digispark ATtiny85 |
| --- | --- | --- |
| 4 | CS | D2 |
| 5 | SID (serial data) | D1 |
| 6 | CLK (serial clock) | D0 |

These are Digispark Arduino pin numbers, not the ATtiny85 package pin numbers.
On the bare ATtiny85, D0/PB0 is physical pin 5, D1/PB1 is physical pin 6, and
D2/PB2 is physical pin 7.

The LCD also needs power and a common ground. Confirm the module's header
numbering and supply requirements before wiring; do not assume the signal
connections alone power the display.

## Other LCD pins

The following are common connections for ST7920-style modules. Check the
specific module documentation and markings before applying power:

| LCD header pin | Typical function | Common connection |
| --- | --- | --- |
| 1 | VSS | Ground |
| 2 | VDD | Module-rated supply (commonly 5 V) |
| 3 | VO | Contrast input; often connected to a potentiometer wiper |
| 7–14 | DB0–DB7 | Parallel data; unused by this sketch |
| 15 | PSB | Low for serial mode on many modules |
| 16 | NC | Usually not connected |
| 17 | RST | Reset; follow the module's requirements |
| 18 | VOUT | Controller voltage output; follow the module documentation |
| 19–20 | LED+/LED− | Backlight; verify polarity and current limiting |

**Tested setup note:** On the LG128649 board used with this sketch, pins **3
(VO/contrast), 15 (PSB), and 17 (RST) were left unconnected**, and the display
worked with the ATtiny85. Connecting those pins as shown in the typical
guidance above also caused no issue in that setup. This is an observation for
the tested board, not a guarantee for other module revisions; in particular,
PSB and reset requirements can vary.

## Example

Upload [`HelloWorld.ino`](HelloWorld.ino) to the Digispark. It initializes the
display and writes a short text test. The signal pin mapping is defined at the
top of the sketch:

```cpp
#define CS 2
#define SID 1
#define CLK 0
```
