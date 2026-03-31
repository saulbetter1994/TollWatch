// =============================================================
//  TollWatch.ino
//  ESP32 firmware that fetches current Hong Kong harbour
//  crossing toll prices and shows them on a Waveshare e-ink
//  display.  Refreshes every REFRESH_MINUTES, then deep-sleeps
//  to save battery.
//
//  Hardware:
//    - ESP32 dev board (any variant)
//    - Waveshare e-ink display: 2.9", 4.2", or 7.5"  (BW)
//
//  Required libraries (Arduino Library Manager):
//    - GxEPD2           (ZinggJM)
//    - Adafruit GFX     (Adafruit)
//    - ArduinoJson      (Benoit Blanchon) — use v6
//
//  Steps:
//    1. Edit config.h — fill in WiFi SSID/password, pick display size.
//    2. Select "ESP32 Dev Module" in Arduino IDE → Tools → Board.
//    3. Set Partition Scheme to "Default" (or larger if needed).
//    4. Upload.  The display refreshes, then the ESP32 sleeps.
// =============================================================

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include "config.h"
#include "api.h"
#include "display.h"

// ---- Deep-sleep duration ------------------------------------
// REFRESH_MINUTES comes from config.h
static const uint64_t SLEEP_DURATION_US =
    (uint64_t)REFRESH_MINUTES * 60ULL * 1000000ULL;

// =============================================================
//  connectWiFi()
//  Attempts to join the network.  Returns true on success.
// =============================================================
bool connectWiFi() {
    Serial.printf("[WiFi] Connecting to \"%s\" ...\n", WIFI_SSID);
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    unsigned long startMs = millis();
    while (WiFi.status() != WL_CONNECTED) {
        if (millis() - startMs > (unsigned long)WIFI_TIMEOUT_SEC * 1000UL) {
            Serial.println("[WiFi] Timed out.");
            return false;
        }
        delay(500);
        Serial.print(".");
    }
    Serial.printf("\n[WiFi] Connected. IP: %s\n",
                  WiFi.localIP().toString().c_str());
    return true;
}

// =============================================================
//  syncTime()
//  Contacts NTP to set the system clock (needed to build the
//  correct date/time parameter for the toll API).
//  Returns true once the clock is set.
// =============================================================
bool syncTime() {
    long gmtOffsetSec  = (long)TIMEZONE_OFFSET_HOURS * 3600L;
    int  daylightOffset = 0;  // HK does not observe DST

    configTime(gmtOffsetSec, daylightOffset, NTP_SERVER);
    Serial.print("[NTP] Waiting for sync");

    unsigned long startMs = millis();
    struct tm timeinfo;
    while (!getLocalTime(&timeinfo)) {
        if (millis() - startMs > (unsigned long)NTP_TIMEOUT_SEC * 1000UL) {
            Serial.println("\n[NTP] Timed out.");
            return false;
        }
        delay(500);
        Serial.print(".");
    }
    char timeBuf[30];
    strftime(timeBuf, sizeof(timeBuf), "%Y-%m-%d %H:%M:%S", &timeinfo);
    Serial.printf("\n[NTP] Time synced: %s\n", timeBuf);
    return true;
}

// =============================================================
//  goToSleep()
//  Powers down WiFi then enters deep sleep for REFRESH_MINUTES.
//  The ESP32 reboots (runs setup() again) when it wakes.
// =============================================================
void goToSleep() {
    Serial.printf("[Sleep] Sleeping for %d minutes...\n", REFRESH_MINUTES);
    WiFi.disconnect(true);
    WiFi.mode(WIFI_OFF);
    esp_sleep_enable_timer_wakeup(SLEEP_DURATION_US);
    delay(100);  // let serial flush
    esp_deep_sleep_start();
    // Execution never reaches here — ESP32 reboots on wake
}

// =============================================================
//  setup()
//  Deep sleep means loop() never runs; all work happens here.
// =============================================================
void setup() {
    Serial.begin(115200);
    Serial.println("\n=== TollWatch booting ===");

    // Initialise display first so we can show a boot screen
    initDisplay();
    showBootScreen();

    // --- Connect to WiFi ---
    if (!connectWiFi()) {
        // WiFi failed — show stale data or error, then sleep and retry
        Serial.println("[Main] WiFi failed — sleeping and retrying.");
        TollData empty = { -1, -1, -1, false };
        showTolls(empty, "--:--");
        goToSleep();
        return;
    }

    // --- Sync time via NTP ---
    if (!syncTime()) {
        Serial.println("[Main] NTP sync failed — sleeping and retrying.");
        TollData empty = { -1, -1, -1, false };
        showTolls(empty, "--:--");
        goToSleep();
        return;
    }

    // --- Fetch toll data ---
    Serial.println("[Main] Fetching toll data...");
    TollData tolls = fetchAllTolls();

    if (tolls.valid) {
        Serial.printf("[Main] CHT=$%.0f  EHC=$%.0f  WHC=$%.0f\n",
                      tolls.cht, tolls.ehc, tolls.whc);
    } else {
        Serial.println("[Main] One or more toll fetches failed.");
    }

    // --- Update display ---
    String updatedAt = getLastUpdatedString();
    showTolls(tolls, updatedAt);
    Serial.println("[Main] Display updated.");

    // --- Sleep until next refresh ---
    goToSleep();
}

// loop() is intentionally empty — the device deep-sleeps and reboots
void loop() {}
