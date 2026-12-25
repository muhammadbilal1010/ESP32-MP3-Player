# Troubleshooting

Checks for common first-build problems, grouped by symptom. Pin numbers
below match the pinout table in the [README](../README.md); always power
the board down before rewiring.

## No tracks are listed

- Confirm the microSD card is formatted **FAT32** and the MP3 files are in
  the **root** of the card, not inside a folder. Folder browsing is listed
  as future firmware work.
- Keep the card to at most **100 MP3 tracks**; that is the number the
  firmware indexes and sorts.
- Check the SPI wiring to the card reader: CLK 18, MISO 19, MOSI 23,
  CS 13, powered from 3V3 with a common GND.
- Try a different card if the reader wiring is correct; a card that the
  ESP32 cannot initialise will show no tracks even though it works in a
  computer.

## Tracks play but there is no audio

- Check the PCM5102A I2S wiring: BCK 26, LRCK (LCK) 25, DIN (DATA) 27,
  VIN 5 V, GND, and **SCK tied to GND** so the DAC uses its internal PLL.
- Confirm the output is connected to the DAC line-out (3.5 mm) and that
  the receiving input is line-level.
- Turn the encoder to raise the volume, and check the OLED volume
  indication changes. One click toggles play/pause, so a single accidental
  click can leave the player paused.

## The OLED is blank or garbled

- Check the I2C wiring: SDA 21, SCL (SCK) 22, VDD 3V3, GND. Swapping SDA
  and SCL is the most common cause of a blank display.
- Confirm the display is a 128x64 SSD1306 module, which is what the
  interface is drawn for.
- If the display works but updates look slow, that is expected on the
  breadboard build: the OLED runs at 100 kHz I2C, and raising it to
  400 kHz is planned for the PCB build.

## The encoder does not respond as expected

- Check the HW-040 wiring: CLK 32, DT 33, SW 14, + 3V3, GND.
- Remember the control scheme: turn for volume/scroll, 1 click
  play-pause, 2 clicks next track, 3 clicks previous track, hold for
  menu. A slow double click may register as two single clicks
  (pause, then resume) instead of next track.
- If rotation direction feels reversed, swap the CLK and DT wires (with
  power off) or reverse the direction in firmware.

## The Wi-Fi dashboard does not load

- Set your Wi-Fi SSID and password at the top of the sketch before
  uploading; the dashboard runs in station mode on your own network.
- Make sure the phone or laptop is on the same network as the ESP32, then
  open the ESP32 address in a browser. The server answers `GET /`,
  `GET /status` and `POST /cmd`.
- Use the serial monitor at **115200 baud** to confirm the board booted
  and joined the network; single-character serial commands also work
  there if the dashboard is unreachable.

## Uploading the sketch fails

- Install the libraries listed in
  [firmware/README.md](../firmware/README.md) first.
- Select **ESP32 Dev Module** as the board before uploading.
- Note the firmware note in the README: the sketch in `firmware/` was
  reconstructed from the project report specifications to document the
  design, and is not the original sketch used on the prototype.

## Before ordering or assembling the PCB

- Verify your ESP32 board is the **30-pin DevKit with pin rows 25.4 mm
  apart**; a 38-pin board will not fit the carrier PCB.
- Check each module pin order against the silkscreen labels and
  jumper-wire any module whose order differs.
- Confirm battery polarity at the charger pads before connecting a cell.
  The battery/charger stage is PCB-stage and is not fitted on the
  breadboard prototype.
