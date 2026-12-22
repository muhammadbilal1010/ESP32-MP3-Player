# ESP32 MP3 / Bluetooth Player — PCB

**Muhammad Bilal — FA23-BCE-061**

A 2-layer motherboard PCB for the ESP32 MP3/Bluetooth music player, using exactly the
same circuit and pin connections as the reference project. The PCB replaces the hand
wiring only — circuit, firmware and modules are unchanged.

## Circuit (unchanged from the project)
- U1 ESP32-WROOM-32 DevKit (30-pin): SD SPI CS=GPIO13 CLK=GPIO18 MISO=GPIO19 MOSI=GPIO23;
  OLED I2C SDA=GPIO21 SCL=GPIO22; PCM5102A I2S LCK=GPIO25 BCK=GPIO26 DIN=GPIO27, SCK=GND;
  encoder CLK=GPIO32 DT=GPIO33 SW=GPIO14; battery sense GPIO34.
- Power: 3.7V Li-ion -> USB-C charger/protection/5V boost module -> S1 switch -> 5V_SW
  -> ESP32 VIN + DAC VIN. ESP32 3V3 rail -> OLED, microSD, encoder. Common ground.
- R1=R2=47k divider: midpoint VBAT/2 -> GPIO34. C1 100uF + C3 100nF on 5V, C2 100nF on 3V3.
  D1 power LED via R3 1k.

## Board specification
- Size 115 x 80 mm, 2-layer FR4, 1.6 mm, HASL/ENIG, green mask, white silkscreen
- Trace width 0.5 mm; DRC minimum trace clearance 0.50 mm; unrouted nets: 0
- Pad drill 0.9 mm, via drill 0.4 mm (20 vias), 4x M3 mounting holes (3.2 mm)

## Files
- `ESP32-MP3-Player-Gerber.zip` — fabrication files (GTL/GBL copper, GTS/GBS mask,
  GTO/GBO silkscreen, GKO outline, TXT drill). Upload this zip to JLCPCB / PCBWay / EasyEDA order.
- `ESP32-MP3-Player-PCB-Templates.pdf` — schematic, assembly view, 1:1 top and bottom
  printable templates, BOM page.
- `PCB-Top.png`, `PCB-Bottom.png` — board previews.
- `BOM.csv`, `Netlist.csv` — components and every net/pin connection.

## Verify before fabrication (important)
1. U1 footprint = common 30-pin ESP32 DevKit V1, rows 25.4 mm apart. Measure your board;
   38-pin boards will not fit.
2. J1-J5 headers use the pin order printed on the silkscreen. If a module's own pin order
   differs, wire it to the labelled pins with jumpers instead of plugging it straight in.
3. PCM5102A jumpers set for standard I2S; SCK grounded on the PCB (internal PLL mode).
4. Confirm battery polarity at J6/J5 before first power-on. 3.7V Li-ion cell only.
5. Print templates at 100% (no fit-to-page) and check the outline measures 115 x 80 mm.
