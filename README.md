# Wireless LED Matrix

> A WiFi-controlled scrolling LED matrix built with a NodeMCU and a MAX7219 32x8 display. I wanted to scroll custom text from my phone without re-flashing the board every time, so I added a web interface over WiFi. Powered by a 3.7V LiPo battery, small enough to hold in one hand.

`PROJ-05 · Embedded · Wireless · 2026`

**Tags:** `Embedded` · `Wireless`

![Wireless LED Matrix](images/matrix-finished.jpg)

- **Type:** Personal build
- **MCU:** NodeMCU (ESP8266)
- **Display:** MAX7219 32x8
- **Power:** 3.7V 2000mAh LiPo
- **Status:** Working prototype

## The idea

I had seen those scrolling LED name badges online and thought they looked cool, but most of them need a USB cable and special software to change the text. I wanted something I could control from my phone, over WiFi, without plugging anything in. The ESP8266 (NodeMCU) has built-in WiFi and costs almost nothing, so it was the obvious choice. Pair it with a MAX7219 LED matrix module, write a simple web server, and you have a wireless scrolling display.

> // goal: scroll custom text from a phone, no USB cable needed.

## The hardware

The setup is simple. The NodeMCU drives four chained MAX7219 8x8 LED modules (32x8 total) over SPI. The whole thing runs off a 3.7V 2000mAh LiPo battery, which is enough for several hours of use. The ESP8266 is a power-hungry chip when WiFi is active, but the battery holds up fine for a portable demo.

I laid everything out on a breadboard first to make sure the wiring was correct, then moved to a more compact setup. The Fritzing diagram shows how the NodeMCU connects to the matrix: DIN to GPIO, CS to another GPIO, and CLK to a third. Power comes straight from the battery through the NodeMCU's voltage regulator.

![Fritzing breadboard view of the NodeMCU and LED matrix wiring](images/ffritzingmatrix.png)

*FIG 1: Fritzing diagram. NodeMCU on breadboard, wired to the MAX7219 matrix with a LiPo battery for power.*

![NodeMCU ESP8266 microcontroller board](images/nodemcu.png)

*FIG 2: NodeMCU (ESP8266). The chip that makes it all wireless.*

## The breadboard build

First step was wiring everything on a breadboard. The MAX7219 module has five pins: VCC, GND, DIN, CS, and CLK. Three of those go to GPIO pins on the NodeMCU, and the other two are power. The module runs at 5V but the NodeMCU's 3.3V GPIO pins work fine for driving it. The LiPo battery connects to the NodeMCU's VIN pin, which has a built-in regulator.

![Breadboard with NodeMCU and LED matrix wired together](images/breadbard.png)

*FIG 3: The breadboard prototype. Messy wires, but it works.*

![MAX7219 LED matrix module close-up](images/matrix.png)

*FIG 4: The MAX7219 32x8 LED matrix module. Four 8x8 displays chained together.*

## The software

The NodeMCU runs a small web server. When you connect to it from your phone, it serves a page with a text input and a submit button. Type something, hit send, and the text scrolls across the matrix. The ESP8266 handles the WiFi and the web server, while the MAX7219 library takes care of the LED multiplexing.

The code is straightforward Arduino C++. The ESP8266WiFi library handles the access point mode, and MD_Parola or a similar library drives the scrolling text on the matrix. The whole thing compiles in the Arduino IDE and uploads over USB. After that, it is entirely wireless.

> // the web interface is dead simple: one text field, one button, done.

## The demo

The video shows the matrix in action. I typed "ANTHONY" from my phone and it started scrolling immediately. The text scrolls left at a steady pace, and you can change it anytime by opening the web page again. The battery lasts long enough for a demo, and the whole thing fits in the palm of your hand.

[▶ Watch the demo video](images/led-matrix-demo.mp4)

*FIG 5: Demo video. Custom text scrolling on the LED matrix, controlled wirelessly from a phone.*

## What I learned

This project taught me a lot about SPI communication, WiFi on embedded devices, and power management with LiPo batteries. The ESP8266 is surprisingly capable for its price, and driving LED matrices is easier than I expected once you understand the MAX7219 protocol. The hardest part was getting the web interface to work reliably on different phones, but once that was sorted the rest was smooth sailing.

## Specifications

**Hardware**
- **MCU:** NodeMCU (ESP8266)
- **Display:** MAX7219 32x8
- **Protocol:** SPI
- **Battery:** 3.7V 2000mAh LiPo

**Software**
- **IDE:** Arduino IDE
- **Language:** C++ (Arduino)
- **WiFi:** ESP8266WiFi AP mode
- **Interface:** Web server (phone)

**Breadboard**
- **Wiring:** SPI (3 GPIO)
- **Tools:** Fritzing

## Files
| File | Description |
| --- | --- |
| [`led_matrix_server/`](led_matrix_server) | Arduino sketch for the ESP8266 web server |
| `.gitignore` | Git ignore rules |
| `index.html` | Web interface |
| `README.md` | This file |

---

*Source files for this project. The files in this repository are the source of truth — open them in the tool listed above to inspect or edit the design.*
