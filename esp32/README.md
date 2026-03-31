# TollWatch — ESP32 E-Ink

Standalone e-ink display showing live HK harbour crossing toll prices. ESP32 handles WiFi + API + display, no phone needed.

---

## How it works

1. ESP32 wakes from deep sleep
2. Connects to WiFi and syncs time via NTP (UTC+8)
3. Fetches current private-car toll for each tunnel from the HKeMobility API
4. Renders prices on the e-ink display
5. Sleeps for 5 minutes, then repeats

E-ink retains its image with no power, and the ESP32 deep-sleeps between updates — suitable for USB or battery operation.

---

## Hardware

| Part | Notes |
|------|-------|
| ESP32 dev board | Any variant (ESP32-WROOM, ESP32-S3, etc.) |
| Waveshare e-ink display | 2.9", 4.2", or 7.5" black-and-white |
| USB cable + power supply | 5 V micro-USB or USB-C depending on your board |
| Jumper wires | 7 wires needed |

The **4.2" (400 x 300)** is the best fit — large enough to read comfortably, easy to source.

---

## Wiring

| E-ink pin | ESP32 GPIO | Notes |
|-----------|-----------|-------|
| VCC       | 3.3V      | 3.3 V only — do NOT use 5 V |
| GND       | GND       | |
| DIN (MOSI)| GPIO 23   | Hardware SPI |
| CLK (SCK) | GPIO 18   | Hardware SPI |
| CS        | GPIO 5    | `PIN_CS` in config.h |
| DC        | GPIO 17   | `PIN_DC` in config.h |
| RST       | GPIO 16   | `PIN_RST` in config.h |
| BUSY      | GPIO 4    | `PIN_BUSY` in config.h |

---

## Software setup

### 1. Install Arduino IDE

Download from [arduino.cc/en/software](https://www.arduino.cc/en/software). Version 2.x recommended.

### 2. Add ESP32 board support

1. Open **File > Preferences**
2. In *Additional boards manager URLs*, paste:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
3. Open **Tools > Board > Boards Manager**, search **esp32**, install **esp32 by Espressif Systems**.

### 3. Install required libraries

Open **Tools > Manage Libraries** and install:

| Library | Author | Version |
|---------|--------|---------|
| **GxEPD2** | ZinggJM | latest |
| **Adafruit GFX Library** | Adafruit | latest |
| **ArduinoJson** | Benoit Blanchon | **6.x** (not v5 or v7) |

### 4. Configure

Edit `firmware/config.h`:

```cpp
#define WIFI_SSID     "your_ssid"
#define WIFI_PASSWORD "your_password"
#define DISPLAY_SIZE  42    // 29, 42, or 75
#define REFRESH_MINUTES 5
```

### 5. Upload

1. Plug ESP32 into USB
2. **Tools > Board > ESP32 Arduino > ESP32 Dev Module**
3. **Tools > Port** — select the port that appeared
4. **Tools > Partition Scheme > Default**
5. Open `firmware/TollWatch.ino` and click **Upload**

Serial Monitor (115200 baud) shows progress logs.

---

## Troubleshooting

| Symptom | Fix |
|---------|-----|
| Display stays blank | Check wiring, VCC must be 3.3 V not 5 V |
| `[WiFi] Timed out` | Check SSID and password in config.h |
| `[API] HTTP error 403` | Referer header may have changed |
| `[NTP] Timed out` | Try `time.google.com` in config.h |
| Compile error about display type | DISPLAY_SIZE must match your panel |
| `Sketch too large` | Change Partition Scheme to "Huge APP" |

---

## Project structure

```
esp32/
  firmware/
    TollWatch.ino   — main sketch
    config.h        — WiFi + hardware settings
    display.h       — GxEPD2 drawing, multi-size layout
    api.h           — HKeMobility API fetch + JSON parsing
  data/
    sample_response.json — example API responses
```
