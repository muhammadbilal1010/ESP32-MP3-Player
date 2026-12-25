# ESP32 MP3 Player

![ESP32](https://img.shields.io/badge/ESP32-WROOM--32-red)
![Arduino](https://img.shields.io/badge/Arduino-ESP32%20core-teal)
![EasyEDA](https://img.shields.io/badge/PCB-EasyEDA%20Pro-blue)
![KiCad](https://img.shields.io/badge/PCB-KiCad%207-blue)
![DRC](https://img.shields.io/badge/DRC-All%20(0)%20clean-green)

A standalone MP3 player built around an ESP32: MP3 files are read from a
microSD card over SPI, decoded in software (Helix), and played through a
PCM5102A I2S DAC to a 3.5 mm line-out. A 128×64 SSD1306 OLED shows the
interface, a single HW-040 rotary encoder handles all local control, and a
built-in Wi-Fi web dashboard provides remote playback and volume control.
A custom 115 × 80 mm carrier PCB takes the design from breadboard to a
battery-powered unit.

![Breadboard prototype](images/breadboard-prototype.jpg)
*Working breadboard prototype (from the project report).*

## Features

- **microSD playback** — FAT32 card over SPI at 1 MHz, up to 100 MP3 tracks
  indexed and sorted, ID3 tags skipped, automatic next-track on EOF
- **Software MP3 decoding** — Helix decoder via AudioTools, 44.1 kHz /
  16-bit / stereo I2S to a PCM5102A DAC (SCK tied to GND, internal PLL)
- **OLED interface** — player screen with scrolling title, volume and
  progress bar; menu and track-list screens; only changed display columns
  are sent over I2C so audio never stalls
- **One-knob control** — turn for volume/scroll, 1 click play-pause,
  2 clicks next, 3 clicks previous, hold for menu
- **Wi-Fi web dashboard** — station mode HTTP server (`GET /`,
  `GET /status`, `POST /cmd`) for remote control from a phone or laptop
- **Serial control** — single-character commands at 115200 baud
- **Custom PCB** — 115 × 80 mm, 2-layer carrier board with labelled module
  headers, Li-ion charger/5 V boost stage, power switch and a 47 kΩ/47 kΩ
  battery-voltage divider into GPIO34; DRC clean in EasyEDA Pro

![Circuit schematic](images/circuit-schematic.png)
*Complete target wiring diagram (from the project report).*

## Hardware and pinout

| Module | Job | Connection | ESP32 / power pins |
|---|---|---|---|
| ESP32 DevKit | Runs the program and Wi-Fi server | — | VIN (5 V), 3V3, GND |
| microSD card reader | Stores MP3 songs | SPI | CLK 18, MISO 19, MOSI 23, CS 13, 3V3, GND |
| PCM5102A DAC | I2S numbers → analogue line-out | I2S | BCK 26, LRCK (LCK) 25, DIN (DATA) 27, SCK → GND, VIN 5 V, GND |
| SSD1306 OLED (yellow) | Shows the interface | I2C | SDA 21, SCL (SCK) 22, VDD 3V3, GND |
| HW-040 rotary encoder | Turn and press input | Digital + interrupt | CLK 32, DT 33, SW 14, + 3V3, GND |
| Battery divider *(PCB stage)* | Battery level monitoring | Analog in | R1 47 kΩ / R2 47 kΩ midpoint → GPIO34 |

Power: on the breadboard the player runs from wired power. In the PCB build
a single-cell 3.7 V Li-ion battery feeds a charger/5 V boost module; the
switched 5 V rail (through switch S1) powers the ESP32 VIN and the DAC,
while the ESP32's 3.3 V rail powers the SD reader, OLED and encoder. A full
4.2 V battery gives 2.1 V at GPIO34 through the equal divider — safely
inside the ADC range. Full component-by-component explanation:
[docs/ESP32-MP3-Player-Circuit-Explanation.md](docs/ESP32-MP3-Player-Circuit-Explanation.md).

## How it works

```
[songFile] --> [copier] --> [MP3 decoder] --> [sdVolume] --> [I2S output]
   microSD      512 B/call     Helix decode     software vol    PCM5102A
```

Everything runs in one non-blocking Arduino program: `loop()` services web
requests, reads the encoder/button, copies one 512-byte audio chunk and
redraws the OLED at most every 50 ms, so playback never stutters. Details
of every module, the maths behind the bus speeds and the UI are in the
[project report](report/ESP32-MP3-Player-Project-Report.pdf).

![Web dashboard](images/web-dashboard.png)
*Wi-Fi web dashboard (from the project report).*

## Custom PCB

115 × 80 mm, 2-layer carrier board: ESP32 DevKit in sockets in the centre,
labelled headers for the OLED, microSD reader, PCM5102A, encoder,
charger/boost module, battery and power switch, plus the divider resistors,
decoupling capacitors, power LED and M3 mounting holes.

| Top | Bottom |
|---|---|
| ![PCB top](images/pcb-top.png) | ![PCB bottom](images/pcb-bottom.png) |

- **DRC:** clean — *All (0), No issues found* in EasyEDA Pro
  (`ESP32-MP3-Player` in the bilalkhan10 account,
  `ESP32-MP3-Player-v6` in leviclipper10)
- **OSHWLab:** https://oshwlab.com/leviclipper10/project_vgnftqor
  (submitted public; backend review was still pending at last check)
- **Fabrication files:** [pcb/ESP32-MP3-Player-Gerber-FINAL-v6.zip](pcb/ESP32-MP3-Player-Gerber-FINAL-v6.zip)
  plus the unzipped layers in [pcb/gerber-final-v6/](pcb/gerber-final-v6/)
- **Editable design:** [KiCad](pcb/kicad/) and [EasyEDA](pcb/easyeda/)
  (Standard JSON + Pro project)
- **1:1 templates, BOM, netlist:** [pcb/](pcb/)

> ⚠️ Before fabricating, verify your ESP32 board is the **30-pin DevKit
> with pin rows 25.4 mm apart** (a 38-pin board will not fit), check each
> module's pin order against the silkscreen labels (jumper-wire any module
> whose order differs), and confirm battery polarity at the charger pads.
> The battery/charger stage is PCB-stage: it is not fitted on the
> breadboard prototype.

![PCB 3D view](images/pcb-3d-report.jpg)
*3D view of the assembled PCB (from the project report).*

## Repository structure

```
ESP32-MP3-Player/
├── README.md
├── report/      Project report PDF (exactly as submitted)
├── firmware/    Arduino sketch + build notes
├── pcb/         Gerbers (final v6), KiCad, EasyEDA, BOM, netlist, templates
├── docs/        Circuit explanation, component by component
└── images/      Prototype, schematic, dashboard and PCB renders
```

## Getting started

1. Wire the modules as in the pinout table (or assemble the PCB).
2. Install the libraries listed in [firmware/README.md](firmware/README.md).
3. Set your Wi-Fi SSID/password at the top of the sketch.
4. Select **ESP32 Dev Module**, upload, put MP3 files in the root of a
   FAT32 microSD card, and press play.

If something does not work first time, see
[docs/TROUBLESHOOTING.md](docs/TROUBLESHOOTING.md) for checks grouped by
symptom (no tracks, no audio, blank OLED, encoder and Wi-Fi dashboard).

> **Firmware note:** the sketch in `firmware/` was reconstructed from the
> project report's specifications to document the design — it is not the
> original sketch used on the prototype. It will be swapped for the
> original when that file is added.

## Project report

[report/ESP32-MP3-Player-Project-Report.pdf](report/ESP32-MP3-Player-Project-Report.pdf)
— Embedded Systems Workshop, Department of Computer Engineering, COMSATS
University Islamabad, 23/12/2026. Included exactly as submitted.

## Team

- **Muhammad Eshan Ali** — CIIT/FA23-BCE-065/ISB
- **Muhammad Bilal** — CIIT/FA23-BCE-061/ISB
- Instructor: **Ahsan Malik**

## Limitations and next steps

- Battery module pending PCB fabrication and assembly
- Raise OLED I2C from 100 kHz to 400 kHz once on PCB traces
- Persist volume/track position with the `Preferences` library
- Folder browsing and more than 100 tracks in future firmware

## Credit

Circuit based on [Huy Vector's ESP32 music player](https://www.huyvector.org/smart-devices/esp32-music-player).
