/*
 * ESP32 MP3 Player
 * ----------------
 * Standalone MP3 player: microSD (SPI) -> Helix MP3 decode -> PCM5102A
 * I2S DAC -> 3.5 mm line-out, with a 128x64 SSD1306 OLED interface,
 * HW-040 rotary-encoder control and a Wi-Fi web dashboard.
 *
 * NOTE: This sketch was reconstructed from the project report
 * (report/ESP32-MP3-Player-Project-Report.pdf) to document the design.
 * It follows the report's pinout, constants and behaviour, but it is not
 * the original sketch used on the breadboard prototype. Replace it with
 * the original .ino when available.
 *
 * Team: Muhammad Eshan Ali (CIIT/FA23-BCE-065/ISB),
 *       Muhammad Bilal     (CIIT/FA23-BCE-061/ISB)
 * Embedded Systems Workshop, COMSATS University Islamabad.
 * Circuit based on Huy Vector's ESP32 music player.
 */

#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "AudioTools.h"
#include "AudioTools/AudioCodecs/CodecMP3Helix.h"

// ------------------------------------------------------------------ config
constexpr const char *WIFI_SSID = "YOUR_WIFI_SSID";      // <-- set yours
constexpr const char *WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

constexpr int DEFAULT_VOLUME = 6;        // 0-100
constexpr uint32_t SD_SPI_HZ = 1000000;  // 1 MHz (breadboard-safe)
constexpr uint32_t HOLD_MS = 650;        // long press
constexpr uint32_t CLICK_GAP_MS = 300;   // multi-click window
constexpr int MAX_TRACKS = 100;
constexpr int OLED_W = 128;
constexpr int OLED_H = 64;
constexpr uint32_t OLED_I2C_HZ = 100000; // 400 kHz once on PCB traces

// -------------------------------------------------------------------- pins
constexpr int SD_CS = 13, SD_MOSI = 23, SD_MISO = 19, SD_CLK = 18;
constexpr int I2S_BCK = 26, I2S_LRCK = 25, I2S_DIN = 27;  // PCM5102A SCK->GND
constexpr int OLED_SDA = 21, OLED_SCL = 22;
constexpr int ENC_CLK = 32, ENC_DT = 33, ENC_SW = 14;
constexpr int VBAT_PIN = 34;  // 47k/47k divider midpoint (PCB stage)

// ------------------------------------------------------------------- audio
I2SStream audioOutput;
VolumeStream sdVolume(audioOutput);
audio_tools::MP3DecoderHelix mp3;
EncodedAudioStream decoded(&sdVolume, &mp3);
StreamCopy copier(512);

Adafruit_SSD1306 display(OLED_W, OLED_H, &Wire, -1);
WebServer server(80);

// ------------------------------------------------------------------- state
String tracks[MAX_TRACKS];
int trackCount = 0;
int currentTrack = 0;
int menuIndex = 0;
int volume = DEFAULT_VOLUME;
bool sdOK = false;
bool playing = false;
bool inMenu = false;
bool inTrackList = false;
File songFile;
uint32_t currentFileSize = 0;
uint32_t lastOledDraw = 0;
uint8_t sent[1024] = {0};  // last frame sent to the OLED

bool activeUntil(uint32_t deadline) {
  return deadline && int32_t(deadline - millis()) > 0;
}

// ----------------------------------------------------------------- encoder
volatile int encoderTicks = 0;
volatile int encoderSteps = 0;
void IRAM_ATTR encoderISR() {
  static uint8_t prev = 0;
  static const int8_t table[16] = {0,-1,1,0, 1,0,0,-1,
                                   -1,0,0,1, 0,1,-1,0};
  uint8_t now = (digitalRead(ENC_CLK) << 1) | digitalRead(ENC_DT);
  encoderTicks += table[(prev << 2) | now];
  prev = now;
  if (encoderTicks >= 4) { encoderSteps++; encoderTicks = 0; }
  if (encoderTicks <= -4) { encoderSteps--; encoderTicks = 0; }
}

// ---------------------------------------------------------------- SD / ID3
bool isMp3(const String &name) {
  if (name.startsWith(".")) return false;  // skip macOS ._ files
  String lower = name;
  lower.toLowerCase();
  return lower.endsWith(".mp3");
}

void scanSD(bool restartPlayback = true) {
  if (restartPlayback) { playing = false; if (songFile) songFile.close(); }
  trackCount = 0;
  sdOK = SD.begin(SD_CS, SPI, SD_SPI_HZ);
  if (!sdOK) return;
  File root = SD.open("/");
  if (!root) { sdOK = false; return; }
  while (true) {
    File entry = root.openNextFile();
    if (!entry) break;
    if (!entry.isDirectory() && isMp3(entry.name()) && trackCount < MAX_TRACKS)
      tracks[trackCount++] = String("/") + entry.name();
    entry.close();
  }
  root.close();
  // insertion sort
  for (int i = 1; i < trackCount; i++) {
    String key = tracks[i];
    int j = i - 1;
    while (j >= 0 && tracks[j] > key) { tracks[j + 1] = tracks[j]; j--; }
    tracks[j + 1] = key;
  }
}

void skipID3(File &file) {
  uint8_t header[10];
  if (file.read(header, 10) != 10) return;
  if (header[0] != 'I' || header[1] != 'D' || header[2] != '3') {
    file.seek(0);
    return;
  }
  const uint32_t size = (uint32_t(header[6]) << 21) |
                        (uint32_t(header[7]) << 14) |
                        (uint32_t(header[8]) << 7) | header[9];
  const uint32_t footer = (header[5] & 0x10) ? 10 : 0;
  file.seek(size + 10 + footer);
}

// ---------------------------------------------------------------- playback
void setVolume(int v) {
  volume = constrain(v, 0, 100);
  sdVolume.setVolume(volume / 100.0f);
}

bool startTrack(int index) {
  if (!sdOK || trackCount == 0) return false;
  currentTrack = ((index % trackCount) + trackCount) % trackCount;
  if (songFile) songFile.close();
  songFile = SD.open(tracks[currentTrack]);
  if (!songFile) { playing = false; return false; }
  currentFileSize = songFile.size();
  skipID3(songFile);
  decoded.begin();
  playing = true;
  return true;
}

void changeTrack(int movement) { startTrack(currentTrack + movement); }

void togglePlay() {
  if (!songFile) { startTrack(currentTrack); return; }
  playing = !playing;
}

// -------------------------------------------------------------------- OLED
// Send only changed columns, in 31-byte chunks, so a full 1 KB frame at
// 100 kHz I2C (~0.1 s) never stalls the audio loop.
void flushOLED() {
  uint8_t *buf = display.getBuffer();
  for (int page = 0; page < 8; page++) {
    int col = 0;
    while (col < OLED_W) {
      if (buf[page * OLED_W + col] == sent[page * OLED_W + col]) { col++; continue; }
      int start = col;
      while (col < OLED_W && col - start < 31 &&
             buf[page * OLED_W + col] != sent[page * OLED_W + col]) col++;
      display.ssd1306_command(0x22); display.ssd1306_command(page);
      display.ssd1306_command(page);
      display.ssd1306_command(0x21); display.ssd1306_command(start);
      display.ssd1306_command(col - 1);
      Wire.beginTransmission(0x3C);
      Wire.write(0x40);
      Wire.write(buf + page * OLED_W + start, col - start);
      Wire.endTransmission();
      memcpy(sent + page * OLED_W + start, buf + page * OLED_W + start,
             col - start);
    }
  }
}

String trackTitle() {
  if (trackCount == 0) return "No tracks";
  String t = tracks[currentTrack];
  if (t.startsWith("/")) t.remove(0, 1);
  return t;
}

void drawPlayer() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print(sdOK ? "SD" : "Wi-Fi Mode");
  display.setCursor(88, 0);
  display.printf("Vol %d", volume);
  // scrolling marquee title
  String title = trackTitle();
  int offset = title.length() > 21 ? (millis() / 300) % (title.length() - 20) : 0;
  display.setCursor(0, 20);
  display.print(title.substring(offset, offset + 21));
  display.setCursor(0, 36);
  display.print(playing ? "Playing" : "Paused");
  if (!sdOK) { display.setCursor(0, 46); display.print(WiFi.localIP()); }
  // progress bar
  uint32_t progress = currentFileSize
      ? (uint32_t)songFile.position() * 128 / currentFileSize : 0;
  display.drawRect(0, 56, 128, 6, SSD1306_WHITE);
  display.fillRect(0, 56, progress, 6, SSD1306_WHITE);
  flushOLED();
}

const char *MENU_ITEMS[] = {"Track List", "Rescan SD", "Volume", "Back"};
constexpr int MENU_COUNT = 4;

void drawMenu() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print("Menu");
  for (int i = 0; i < MENU_COUNT; i++) {
    display.setCursor(0, 14 + i * 12);
    display.print(i == menuIndex ? "> " : "  ");
    display.print(MENU_ITEMS[i]);
  }
  flushOLED();
}

void drawTrackList() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  int first = constrain(currentTrack - 2, 0, max(0, trackCount - 5));
  for (int i = 0; i < 5 && first + i < trackCount; i++) {
    display.setCursor(0, i * 12);
    display.print(first + i == currentTrack ? "> " : "  ");
    String t = tracks[first + i];
    if (t.startsWith("/")) t.remove(0, 1);
    display.print(t.substring(0, 19));
  }
  flushOLED();
}

// ------------------------------------------------------------- web / serial
const char DASHBOARD[] PROGMEM = R"HTML(
<!doctype html><html><head><meta name="viewport" content="width=device-width">
<title>ESP32 Player</title><style>body{background:#111;color:#fff;
font-family:sans-serif;text-align:center}button{font-size:20px;margin:6px;
padding:14px 22px;border:0;border-radius:12px}</style></head><body>
<h1>ESP32 Player</h1><p id="s">Disconnected</p>
<button onclick="cmd('v')">Prev</button>
<button onclick="cmd('p')">Play/Pause</button>
<button onclick="cmd('n')">Next</button><br>
<button onclick="cmd('-')">Vol -</button>
<button onclick="cmd('+')">Vol +</button>
<script>
function cmd(c){fetch('/cmd?c='+c,{method:'POST'})}
setInterval(()=>fetch('/status').then(r=>r.json()).then(j=>{
 document.getElementById('s').textContent=
  j.title+' | '+(j.playing?'Playing':'Paused')+' | Vol '+j.volume;
}).catch(()=>document.getElementById('s').textContent='Disconnected'),2000);
</script></body></html>)HTML";

void doCommand(char c) {
  switch (c) {
    case 'p': togglePlay(); break;
    case 'n': changeTrack(1); break;
    case 'v': changeTrack(-1); break;
    case '+': setVolume(volume + 1); break;
    case '-': setVolume(volume - 1); break;
    case 'r': scanSD(); startTrack(0); break;
    case 'l':
      for (int i = 0; i < trackCount; i++) Serial.println(tracks[i]);
      break;
  }
}

void setupWeb() {
  server.on("/", HTTP_GET, []() {
    server.send_P(200, "text/html", DASHBOARD);
  });
  server.on("/status", HTTP_GET, []() {
    String json = "{\"title\":\"" + trackTitle() + "\",\"playing\":" +
                  (playing ? "true" : "false") + ",\"index\":" +
                  String(currentTrack) + ",\"volume\":" + String(volume) + "}";
    server.send(200, "application/json", json);
  });
  server.on("/cmd", HTTP_POST, []() {
    if (server.hasArg("c") && server.arg("c").length())
      doCommand(server.arg("c")[0]);
    server.send(200, "text/plain", "OK");
  });
  server.begin();
}

void handleSerial() {
  while (Serial.available()) {
    char c = Serial.read();
    if (strchr("pnvr+-l", c)) doCommand(c);
  }
}

// ------------------------------------------------------------------- input
void onTurn(int steps) {
  if (inTrackList) {
    currentTrack = constrain(currentTrack + steps, 0, max(0, trackCount - 1));
  } else if (inMenu) {
    menuIndex = constrain(menuIndex + steps, 0, MENU_COUNT - 1);
  } else {
    setVolume(volume + (abs(steps) > 1 ? steps * 4 : steps));
  }
}

void onClicks(int clicks) {
  if (inMenu) {
    if (clicks == 1) {
      if (menuIndex == 0) { inMenu = false; inTrackList = true; }
      else if (menuIndex == 1) { scanSD(); }
      else if (menuIndex == 3) { inMenu = false; }
    }
    return;
  }
  if (inTrackList) {
    if (clicks == 1) { startTrack(currentTrack); inTrackList = false; }
    return;
  }
  if (clicks == 1) togglePlay();
  else if (clicks == 2) changeTrack(1);
  else if (clicks >= 3) changeTrack(-1);
}

void onHold() {
  if (inTrackList) { inTrackList = false; inMenu = true; }
  else inMenu = !inMenu;
}

void handleButton() {
  static bool wasDown = false;
  static uint32_t downAt = 0, lastClickAt = 0;
  static int clicks = 0;
  static bool holdFired = false;
  bool down = digitalRead(ENC_SW) == LOW;
  uint32_t now = millis();
  if (down && !wasDown) { downAt = now; holdFired = false; }
  if (down && !holdFired && now - downAt >= HOLD_MS) {
    holdFired = true; clicks = 0; onHold();
  }
  if (!down && wasDown && !holdFired) { clicks++; lastClickAt = now; }
  if (clicks && !down && now - lastClickAt >= CLICK_GAP_MS) {
    onClicks(clicks);
    clicks = 0;
  }
  wasDown = down;
}

// -------------------------------------------------------------------- main
void setup() {
  Serial.begin(115200);
  Wire.begin(OLED_SDA, OLED_SCL, OLED_I2C_HZ);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);

  pinMode(ENC_CLK, INPUT_PULLUP);
  pinMode(ENC_DT, INPUT_PULLUP);
  pinMode(ENC_SW, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(ENC_CLK), encoderISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_DT), encoderISR, CHANGE);

  auto cfg = audioOutput.defaultConfig(TX_MODE);
  cfg.pin_bck = I2S_BCK;
  cfg.pin_ws = I2S_LRCK;
  cfg.pin_data = I2S_DIN;
  cfg.sample_rate = 44100;
  cfg.bits_per_sample = 16;
  cfg.channels = 2;
  audioOutput.begin(cfg);
  setVolume(DEFAULT_VOLUME);

  SPI.begin(SD_CLK, SD_MISO, SD_MOSI, SD_CS);
  scanSD(false);
  if (trackCount) startTrack(0);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  setupWeb();
  drawPlayer();
}

void loop() {
  server.handleClient();
  handleSerial();
  handleButton();

  if (encoderSteps) {
    int steps = encoderSteps;
    encoderSteps = 0;
    onTurn(steps);
  }

  if (playing && songFile) {
    if (!copier.copy(decoded, songFile)) changeTrack(1);  // next on EOF
  }

  if (millis() - lastOledDraw >= 50) {
    lastOledDraw = millis();
    if (inTrackList) drawTrackList();
    else if (inMenu) drawMenu();
    else drawPlayer();
  }
}
