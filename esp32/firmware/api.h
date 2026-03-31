#pragma once

// =============================================================
//  TollWatch — api.h
//  Fetches current private-car toll rates for the three HK
//  harbour crossings from the HKeMobility backend.
//
//  API:  GET https://www.hkemobility.gov.hk/api/drss/toll/rate
//        ?tunnel=<cht|ehc|whc>&vehicleType=all&date=YYYY-MM-DD+HH:MM
//  Response (JSON): { "mc": 8.0, "pc": 20.0, "taxi": 25.0, "other": 50.0 }
//  We extract "pc" (private car).
// =============================================================

#include <HTTPClient.h>
#include <ArduinoJson.h>   // ArduinoJson v6 — install via Library Manager
#include <time.h>

// ---- Constants -----------------------------------------------
static const char* API_BASE_URL =
    "https://www.hkemobility.gov.hk/api/drss/toll/rate";
static const char* API_REFERER  =
    "https://www.hkemobility.gov.hk/en/toll-rate";

// Tunnel codes accepted by the API
static const char* TUNNEL_CHT = "cht";  // Cross-Harbour Tunnel  (紅隧)
static const char* TUNNEL_EHC = "ehc";  // Eastern Harbour Crossing (東隧)
static const char* TUNNEL_WHC = "whc";  // Western Harbour Crossing (西隧)

// ---- Data structure ------------------------------------------
struct TollData {
    float cht;   // Cross-Harbour Tunnel — private car (HKD)
    float ehc;   // Eastern Harbour Crossing — private car (HKD)
    float whc;   // Western Harbour Crossing — private car (HKD)
    bool  valid; // false if any fetch failed
};

// =============================================================
//  getCurrentDateTimeParam()
//  Returns current local time formatted as "YYYY-MM-DD+HH:MM"
//  (the format the HKeMobility API expects).
//  Requires NTP to have been synced before calling.
// =============================================================
String getCurrentDateTimeParam() {
    struct tm timeinfo;
    if (!getLocalTime(&timeinfo)) {
        Serial.println("[API] getLocalTime failed");
        return "";
    }
    char buf[20];
    // Example: "2026-03-30+14:05"
    strftime(buf, sizeof(buf), "%Y-%m-%d+%H:%M", &timeinfo);
    return String(buf);
}

// =============================================================
//  getLastUpdatedString()
//  Returns a human-readable "HH:MM" string for the display.
// =============================================================
String getLastUpdatedString() {
    struct tm timeinfo;
    if (!getLocalTime(&timeinfo)) return "--:--";
    char buf[6];
    strftime(buf, sizeof(buf), "%H:%M", &timeinfo);
    return String(buf);
}

// =============================================================
//  fetchTunnelToll()
//  Fetches the private-car toll for one tunnel at the current
//  time.  Returns the price in HKD, or -1.0 on failure.
// =============================================================
float fetchTunnelToll(const char* tunnelCode, const String& dateParam) {
    HTTPClient http;

    String url = String(API_BASE_URL)
               + "?tunnel="      + tunnelCode
               + "&vehicleType=all"
               + "&date="        + dateParam;

    Serial.printf("[API] GET %s\n", url.c_str());

    http.begin(url);
    http.addHeader("Referer",    API_REFERER);
    http.addHeader("User-Agent", "TollWatch/1.0 (ESP32)");
    http.setTimeout(8000);  // 8-second timeout

    int httpCode = http.GET();
    float price  = -1.0f;

    if (httpCode == HTTP_CODE_OK) {
        String payload = http.getString();
        Serial.printf("[API] Response: %s\n", payload.c_str());

        StaticJsonDocument<256> doc;
        DeserializationError err = deserializeJson(doc, payload);

        if (!err) {
            price = doc["pc"].as<float>();  // "pc" = private car
        } else {
            Serial.printf("[API] JSON parse error: %s\n", err.c_str());
        }
    } else {
        Serial.printf("[API] HTTP error %d\n", httpCode);
    }

    http.end();
    return price;
}

// =============================================================
//  fetchAllTolls()
//  Fetches tolls for all three tunnels in sequence.
//  Returns a TollData struct; .valid == false if any call failed.
// =============================================================
TollData fetchAllTolls() {
    TollData data = { -1.0f, -1.0f, -1.0f, false };

    String dateParam = getCurrentDateTimeParam();
    if (dateParam.isEmpty()) {
        Serial.println("[API] Cannot build date param — skipping fetch");
        return data;
    }

    data.cht = fetchTunnelToll(TUNNEL_CHT, dateParam);
    data.ehc = fetchTunnelToll(TUNNEL_EHC, dateParam);
    data.whc = fetchTunnelToll(TUNNEL_WHC, dateParam);

    data.valid = (data.cht >= 0.0f && data.ehc >= 0.0f && data.whc >= 0.0f);
    return data;
}
