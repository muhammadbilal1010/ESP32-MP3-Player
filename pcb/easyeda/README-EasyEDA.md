# ESP32 MP3/Bluetooth Player — Editable PCB

Muhammad Bilal — FA23-BCE-061

## Open in EasyEDA (Standard)
1. Go to easyeda.com and sign in (free account).
2. File > Open > EasyEDA... / Import, and select
   `ESP32-MP3-Player-EasyEDA-PCB.json`.
   (In some versions: top-left menu > File > Open, choose the .json file.)
3. The PCB opens fully editable: footprints (U1, J1-J6, S1, R1-R3, C1-C3, D1),
   named nets on every pad, tracks, vias, silkscreen and board outline.
4. Run Design > Check DRC after any edit, then Fabrication > PCB Fabrication
   File (Gerber) to export fresh Gerbers.

## Open in EasyEDA Pro / KiCad (backup)
`ESP32-MP3-Player.kicad_pcb` + `.kicad_pro` is the same board as a KiCad
project. EasyEDA Pro imports KiCad projects (File > Import > KiCad),
and KiCad itself opens it directly. Use this if the Standard JSON import
misbehaves in your EasyEDA version.

## Same circuit as the project
SD SPI CS=GPIO13 CLK=GPIO18 MISO=GPIO19 MOSI=GPIO23; OLED I2C SDA=GPIO21
SCL=GPIO22; PCM5102A I2S LCK=GPIO25 BCK=GPIO26 DIN=GPIO27 SCK=GND;
encoder CLK=GPIO32 DT=GPIO33 SW=GPIO14; battery divider 47k/47k to GPIO34;
3.7V Li-ion -> charger/boost -> S1 switch -> 5V -> ESP32 VIN + DAC VIN.

## Verify before fabrication
- U1 footprint = 30-pin ESP32 DevKit, rows 25.4 mm apart. Measure yours.
- J1-J5 pin order is as printed on the silkscreen; wire modules to the
  labelled pins if a module's own order differs.
- Board 115 x 80 mm, 2-layer, traces 0.5 mm.
