# TFT-screenn
# Pico Desk Weather Station

So basically, I made a tiny weather station for my desk.

It uses a Raspberry Pi Pico, a 1.3-inch colour screen, a temperature and humidity sensor, and a rotary encoder. It shows the current temperature and humidity, and you can turn the knob to switch between two history graphs. Pressing the knob changes the screen brightness.

Pretty much a mini weather station that doesn't need to be connected to the internet to tell me if my room is hot.

## Why I made this

I made this for the Half Life program because I wanted to try making a PCB with a small colour display.

I could've just connected everything with jumper wires, but I wanted to design the whole thing myself in KiCad. So here we are.

I learned quite a bit about connecting displays, routing traces, using sensors and making the PCB layout. There were definitely some confusing moments, but that's part of it.

## How does it work?

The Pico is basically the brain of the whole thing.

The screen shows the temperature and humidity collected by the AHT10 sensor. The rotary encoder lets me move between the different pages, and pressing it changes the brightness.

I also added a little backlight control circuit using a MOSFET, so I can dim the screen instead of having it at full brightness all the time.

The readings update every 2 seconds, and the station saves one reading every minute for the graphs.
## Pin connections

| Signal           | Pico pin  |
| ---------------- | --------- |
| Screen SCK       | GP18      |
| Screen MOSI      | GP19      |
| Screen CS        | GP17      |
| Screen DC        | GP20      |
| Screen RESET     | GP21      |
| Screen Backlight | GP22      |
| Encoder A        | GP14      |
| Encoder B        | GP15      |
| Encoder Button   | GP13      |
| Sensor SDA       | GP4       |
| Sensor SCL       | GP5       |
| Power            | 3V3 / GND |

## Parts and cost

Here's everything I'm planning to use.

| Part                          | Quantity | Price |
| ------------------------------| -------: | ----: |
| Raspberry Pi Pico H           |        1 |  ₹759 |
| 1.3" ST7789 display           |        1 |  ₹489 |
| AHT10 sensor                  |        1 |  ₹269 |
| Rotary encoder                |        1 |  ₹269 |
| AO3401A MOSFET                |        1 |  ₹179 |
| 100 ohm resistor              |        1 |   ₹95 |
| 10k resistor                  |        1 |  ₹129 |
| 10uF capacitor                |        1 |  ₹185 |
| 100nF capacitor               |        1 |  ₹105 |
| Pin headers                   |        1 |   ₹99 |
| Micro USB cable               |        1 |  ₹103 |
| Encoder knobs                 |        2 |  ₹196 |
| PCB manufacturing (5 boards)	

**Total: approximately ₹2,877**

Prices are from Amazon.in on 1 November 2026, so they might change. The links and full parts list are in `BOM.csv`.

I haven't bought the components yet. I want to get the design approved first, then order everything and solder it myself.

## Firmware

The firmware is written in Arduino IDE.

I'm using:

- Adafruit GFX
- Adafruit ST7735 and ST7789
- Adafruit AHTX0

The code is in `firmware/weather-station.ino`.

One small problem: I haven't actually tested it on the real hardware yet because I don't have the components. So the code is written, but we'll see how it behaves when everything arrives.

If the screen colours look weird or inverted, there's also a fix using `tft.invertDisplay(true);`.

## Files

Everything is organised like this:

- `TFT screen weather.kicad_pro` – KiCad project
- `TFT screen weather.kicad_sch` – Schematic
- `TFT screen weather.kicad_pcb` – PCB layout
- `production/` – Manufacturing files
- `images/` – Project screenshots
- `firmware/` – Arduino code
- `BOM.csv` – Parts list

## Current progress

The PCB design is done, and DRC shows 0 errors.

I also added a ground fill and some weather-themed artwork on the back because an empty PCB is boring.

There are still some silkscreen warnings because the artwork overlaps with some through-hole pads. I'll need to sort those out before manufacturing.

The display also needs one final pin-order check before I order the parts.

That's pretty much the project!

Now I just need to get the parts, solder everything together and hopefully make this thing work on the first try.

*Hopefully.*

<img width="1920" height="1005" alt="15" src="https://github.com/user-attachments/assets/b97930e2-ec08-4db7-acf8-7898413e6845" />
<img width="1920" height="1030" alt="14" src="https://github.com/user-attachments/assets/771d5d6c-b416-4916-b239-76b3d3fd7c34" />
<img width="1920" height="1080" alt="13" src="https://github.com/user-attachments/assets/773cffcb-f6db-4d2d-9c0d-d3f94725c30d" />
<img width="1920" height="1080" alt="12" src="https://github.com/user-attachments/assets/b49ef59b-f59d-478f-9325-ac55d79efc76" />
<img width="1920" height="1080" alt="11" src="https://github.com/user-attachments/assets/1ec7003b-5dda-45ec-8976-73fa45280a2c" />
<img width="1920" height="1033" alt="10" src="https://github.com/user-attachments/assets/c0e3e642-638e-4ab6-8b5f-859fdf6c7c95" />
<img width="1920" height="1012" alt="9" src="https://github.com/user-attachments/assets/a65fe28e-7696-4783-a818-77d30fbc75ed" />
<img width="1920" height="1036" alt="8" src="https://github.com/user-attachments/assets/ee9e0d81-16aa-456d-82f4-456018fd6f9f" />
<img width="1920" height="1019" alt="7" src="https://github.com/user-attachments/assets/85d6b266-784b-441a-8552-7df6c77bfe7e" />
<img width="696" height="729" alt="6" src="https://github.com/user-attachments/assets/8089743f-2ac8-48a8-9aed-4279009c9e17" />
<img width="1920" height="1029" alt="5" src="https://github.com/user-attachments/assets/277618a6-acd5-4c53-8193-c3860b75fae3" />
<img width="1641" height="879" alt="4" src="https://github.com/user-attachments/assets/21eb45a8-a50a-4886-85ca-dac641d88f59" />
<img width="1920" height="1029" alt="3" src="https://github.com/user-attachments/assets/3390eff9-b84f-4bd8-ace9-711fc1529b33" />
<img width="1197" height="963" alt="2" src="https://github.com/user-attachments/assets/7b41aa2a-00e9-45d4-8926-8a71fcdca42a" />
<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/9920577b-9b97-4e85-8c71-94fcf76f3bd4" />
<img width="1920" height="1003" alt="23" src="https://github.com/user-attachments/assets/fd3bda46-98a2-4abb-a2a9-88e39cc90ea7" />
<img width="1920" height="1027" alt="22" src="https://github.com/user-attachments/assets/c7a662ba-319d-4739-b94a-25091dbfa071" />
<img width="1920" height="1027" alt="21" src="https://github.com/user-attachments/assets/3a5d48ec-a4d3-4f7e-8434-b6f9f60617c5" />
<img width="1920" height="1014" alt="20" src="https://github.com/user-attachments/assets/af5cde81-8021-4686-90a2-a04666172dd5" />
<img width="1920" height="1030" alt="19" src="https://github.com/user-attachments/assets/56757d9d-72e3-459f-a4aa-43bfb930230d" />
<img width="1920" height="1029" alt="18" src="https://github.com/user-attachments/assets/6cf17bb1-b0c3-4de7-bac3-6f3a3d79993f" />
<img width="1920" height="1028" alt="17" src="https://github.com/user-attachments/assets/b2c042be-8544-417c-aa1d-8133e398a385" />
<img width="1920" height="1032" alt="16" src="https://github.com/user-attachments/assets/d87b191a-55ca-4d33-8b32-a3325db572c8" />








