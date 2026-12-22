# PCB — ESP32 MP3 Player carrier board

115 × 80 mm, 2-layer, 1.6 mm FR4 (HASL or ENIG). ESP32 DevKit in sockets,
labelled headers for OLED, microSD, PCM5102A DAC, HW-040 encoder,
charger/5 V boost module, battery and power switch S1; 47 kΩ/47 kΩ battery
divider to GPIO34, decoupling capacitors, power LED, 4× M3 mounting holes.

**DRC:** clean in EasyEDA Pro — *All (0), No issues found*
(`ESP32-MP3-Player` in bilalkhan10, `ESP32-MP3-Player-v6` in leviclipper10).
OSHWLab: https://oshwlab.com/leviclipper10/project_vgnftqor
(submitted public; backend review pending at last check).

## Files

- `ESP32-MP3-Player-Gerber-FINAL-v6.zip` — fabrication package (use this)
- `gerber-final-v6/` — same Gerber/drill layers, unzipped
- `kicad/` — editable KiCad board + project
- `easyeda/` — EasyEDA Standard PCB JSON and EasyEDA Pro project
- `ESP32-MP3-Player-PCB-Templates.pdf` — schematic, assembly view,
  1:1 top/bottom templates (print at 100%, check 115 × 80 mm outline)
- `BOM.csv`, `Netlist.csv`, `README-PCB.md`

## Before fabricating

- ESP32 footprint assumes the **30-pin DevKit, rows 25.4 mm apart** —
  measure yours; a 38-pin board will not fit.
- Header pin orders are printed on the silkscreen; jumper-wire any module
  whose own order differs instead of plugging it straight in.
- PCM5102A jumpers set for standard I2S; SCK is grounded on the PCB.
- Check battery polarity at the charger/battery pads before first power-on.
- The battery/charger stage is PCB-stage only; the breadboard prototype
  runs from wired power.
