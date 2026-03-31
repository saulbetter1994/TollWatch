#pragma once

// =============================================================
//  TollWatch — config.h
//  Copy this file and fill in your actual WiFi credentials.
//  All user-tunable settings live here.
// =============================================================

// ----- WiFi -----
#define WIFI_SSID     "your_ssid"
#define WIFI_PASSWORD "your_password"

// How long to wait for WiFi before giving up (seconds)
#define WIFI_TIMEOUT_SEC 20

// ----- Display size -----
// Uncomment the line that matches your Waveshare e-ink panel:
//   29  →  2.9" (296 × 128)
//   42  →  4.2" (400 × 300)   ← default
//   75  →  7.5" (800 × 480)
#define DISPLAY_SIZE 42

// ----- SPI pins (ESP32 defaults — change if you wired differently) -----
#define PIN_CS    5
#define PIN_DC   17
#define PIN_RST  16
#define PIN_BUSY  4
// CLK and MOSI use the hardware SPI defaults: GPIO 18 and GPIO 23

// ----- Behaviour -----
// How often to wake and refresh the display (minutes)
#define REFRESH_MINUTES 5

// Hong Kong is UTC+8; change if you move the device
#define TIMEZONE_OFFSET_HOURS 8

// NTP server used to get the current time after WiFi connects
#define NTP_SERVER "pool.ntp.org"

// Seconds to wait for NTP sync before giving up
#define NTP_TIMEOUT_SEC 10
