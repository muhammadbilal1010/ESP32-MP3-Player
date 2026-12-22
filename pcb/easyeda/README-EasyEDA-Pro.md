# ESP32 MP3/Bluetooth Player — EasyEDA Pro project

Muhammad Bilal — FA23-BCE-061

This is a native EasyEDA Pro folder project (.eprj3) containing:
- Schematic1/P1 — schematic, 20 parts, named nets
- PCB1 — routed 115 x 80 mm, 2-layer PCB, 20 footprints, 20 vias

## Open it in EasyEDA Pro (pro.easyeda.com/editor)
1. Download and unzip `ESP32-MP3-Player-EasyEDA-Pro.zip`.
2. In the editor: File > Import, and select the unzipped
   `ESP32-MP3-Player` project folder / `ESP32-MP3-Player.eprj3` file
   (menu wording varies by version; in the desktop client you can also
   double-click the .eprj3 file).
3. Open Schematic1 and PCB1. Run DRC in the PCB editor before exporting.
4. Export fabrication files: File > Export > PCB Fabrication File (Gerber).

## If the web editor will not take the folder project
Use either fallback, both in the parent folder:
- `ESP32-MP3-Player-Editable-PCB.zip` — KiCad project; in EasyEDA Pro use
  File > Import > KiCad and select the zip.
- `ESP32-MP3-Player-EasyEDA-PCB.json` — EasyEDA Standard PCB; in Pro use
  File > Import > EasyEDA (Standard).

## Circuit (same as the reference project)
SD SPI CS=GPIO13 CLK=GPIO18 MISO=GPIO19 MOSI=GPIO23; OLED I2C SDA=GPIO21
SCL=GPIO22; PCM5102A I2S LCK=GPIO25 BCK=GPIO26 DIN=GPIO27 SCK=GND;
encoder CLK=GPIO32 DT=GPIO33 SW=GPIO14; 47k/47k divider to GPIO34;
3.7V Li-ion -> charger/boost -> S1 switch -> 5V -> ESP32 VIN + DAC VIN.

## Verify before fabrication
- U1 footprint = 30-pin ESP32 DevKit, rows 25.4 mm apart. Measure yours.
- Module header pin order is as labelled; wire to labelled pins if a
  module's own order differs.
- Local format validation passed (0 errors) and schematic/PCB netlists
  match (62 pins). Run the client's own DRC after import — the local
  checker uses simplified geometry and flags some tight clearances.
