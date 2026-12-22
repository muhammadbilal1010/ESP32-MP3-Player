ESP32 MP3/Bluetooth Player PCB - FINAL v6 Gerber (Muhammad Bilal FA23-BCE-061)

This package supersedes ESP32-MP3-Player-Gerber.zip (the first version).
It was exported from the final v6 board that passed EasyEDA Pro DRC clean
(All (0), No issues found) and is saved as ESP32-MP3-Player in the
bilalkhan10 EasyEDA account and ESP32-MP3-Player-v6 in leviclipper10.

Differences from the first Gerber: via drill 0.5 mm (was 0.4 mm, below
EasyEDA minimum), smaller U1 pads, junction vias at layer changes, and
explicit links joining the 5V_SW / 3V3 / GND copper islands EasyEDA
flagged. Use THIS zip for submission/fabrication, not the first one.

Board: 115 x 80 mm, 2-layer, 1.6 mm FR4, HASL or ENIG.
Files: top/bottom copper, top/bottom solder mask, top/bottom silkscreen,
edge cuts (outline), Excellon drill (mm).

Before fabricating, still verify: ESP32 footprint is 30-pin DevKit with
rows 25.4 mm apart, module header pin orders match the silkscreen labels,
and battery polarity at J5/J6.
