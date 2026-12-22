# Firmware

`ESP32_MP3_Player/ESP32_MP3_Player.ino` — Arduino sketch for the player.

> **Reconstructed sketch:** this file was rebuilt from the project report's
> specifications (pinout, constants, module behaviour) to document the
> design. It is not the original sketch flashed on the breadboard
> prototype; swap in the original `.ino` when available.

## Board settings

- Board: **ESP32 Dev Module** (original ESP32-WROOM-32)
- Upload speed: 921600 (115200 if unstable)
- Serial monitor: 115200 baud

## Libraries

Install via Arduino Library Manager / GitHub:

- `Wire`, `SPI`, `SD`, `WiFi`, `WebServer` (bundled with the ESP32 core)
- **Adafruit GFX Library**
- **Adafruit SSD1306**
- **AudioTools** (with `CodecMP3Helix`) — https://github.com/pschatzmann/arduino-audio-tools

## Before uploading

Set your network at the top of the sketch:

```cpp
constexpr const char *WIFI_SSID = "YOUR_WIFI_SSID";
constexpr const char *WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
```

## Wiring

| Module | ESP32 pins |
|---|---|
| microSD (SPI) | CLK 18, MISO 19, MOSI 23, CS 13, 3V3, GND |
| PCM5102A (I2S) | BCK 26, LRCK 25, DIN 27, SCK → GND, VIN 5 V, GND |
| SSD1306 OLED (I2C) | SDA 21, SCL 22, VDD 3V3, GND |
| HW-040 encoder | CLK 32, DT 33, SW 14, + 3V3, GND |
| Battery divider (PCB) | 47 kΩ/47 kΩ midpoint → GPIO34 |

## Controls

- **Encoder:** turn = volume (player) / scroll (menu, track list);
  1 click = play-pause / select; 2 clicks = next; 3 clicks = previous;
  hold 650 ms = menu / back
- **Web dashboard:** open the ESP32's IP address in a browser
  (`GET /`, `GET /status`, `POST /cmd?c=p|n|v|+|-`)
- **Serial (115200):** `p` play-pause, `n` next, `v` previous,
  `r` rescan SD, `+`/`-` volume, `l` list tracks

MP3 files go in the root of a FAT32 microSD card (max 100 tracks indexed).
