#pragma once

// =============================================================
//  TollWatch — display.h
//  E-ink display helpers using GxEPD2 + Adafruit GFX.
//
//  Supported panels (set DISPLAY_SIZE in config.h):
//    29  →  Waveshare 2.9" BW (296 × 128)
//    42  →  Waveshare 4.2" BW (400 × 300)  ← default
//    75  →  Waveshare 7.5" BW (800 × 480)
//
//  Libraries required (install via Arduino Library Manager):
//    - GxEPD2         by ZinggJM
//    - Adafruit GFX   by Adafruit
// =============================================================

#include <GxEPD2_BW.h>
#include <Fonts/FreeMonoBold9pt7b.h>
#include <Fonts/FreeMonoBold12pt7b.h>
#include <Fonts/FreeMonoBold18pt7b.h>
#include "config.h"
#include "api.h"

// ---- Select display driver based on DISPLAY_SIZE ------------
#if DISPLAY_SIZE == 29
  // Waveshare 2.9" 296×128
  #include <gdew029t5d.h>
  GxEPD2_BW<GxEPD2_290_T5D, GxEPD2_290_T5D::HEIGHT>
    display(PIN_CS, PIN_DC, PIN_RST, PIN_BUSY);
  #define DISP_W  296
  #define DISP_H  128

#elif DISPLAY_SIZE == 42
  // Waveshare 4.2" 400×300
  #include <gdew042t2.h>
  GxEPD2_BW<GxEPD2_420_M01, GxEPD2_420_M01::HEIGHT>
    display(PIN_CS, PIN_DC, PIN_RST, PIN_BUSY);
  #define DISP_W  400
  #define DISP_H  300

#elif DISPLAY_SIZE == 75
  // Waveshare 7.5" 800×480
  #include <gdew075t7.h>
  GxEPD2_BW<GxEPD2_750_T7, GxEPD2_750_T7::HEIGHT / 2>
    display(PIN_CS, PIN_DC, PIN_RST, PIN_BUSY);
  #define DISP_W  800
  #define DISP_H  480

#else
  #error "Unknown DISPLAY_SIZE. Set it to 29, 42, or 75 in config.h"
#endif

// ---- Colour aliases -----------------------------------------
#define CLR_BLACK GxEPD_BLACK
#define CLR_WHITE GxEPD_WHITE

// =============================================================
//  initDisplay()
//  Call once in setup() before any drawing.
// =============================================================
void initDisplay() {
    display.init(115200);
    display.setRotation(1);  // landscape
    display.setTextColor(CLR_BLACK);
}

// =============================================================
//  drawCenteredText()
//  Utility: draw a string centred at (cx, y).
// =============================================================
static void drawCenteredText(const char* text, int16_t cx, int16_t y) {
    int16_t  x1, y1;
    uint16_t w, h;
    display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
    display.setCursor(cx - w / 2, y);
    display.print(text);
}

// =============================================================
//  drawTollRow()
//  Draws one row: "CHT  $20" style.
//  labelX   = left edge of label column
//  priceX   = left edge of price column
//  y        = baseline y coordinate
// =============================================================
static void drawTollRow(const char* label, float price,
                        int16_t labelX, int16_t priceX, int16_t y) {
    display.setCursor(labelX, y);
    display.print(label);

    display.setCursor(priceX, y);
    if (price < 0.0f) {
        display.print("--");
    } else {
        // Print as integer if it's a whole number, else one decimal
        if (price == (int)price) {
            display.printf("$%d", (int)price);
        } else {
            display.printf("$%.1f", price);
        }
    }
}

// =============================================================
//  showTolls()
//  Main drawing function.  Call this with the latest TollData.
//  Handles all three supported display sizes.
// =============================================================
void showTolls(const TollData& tolls, const String& updatedAt) {

    display.setFullWindow();
    display.firstPage();

    do {
        display.fillScreen(CLR_WHITE);

        // ---- Header ------------------------------------------
        display.setFont(&FreeMonoBold12pt7b);
        const char* header = "HK Tunnel Tolls";
        drawCenteredText(header, DISP_W / 2, 22);

        // Divider line
        display.drawLine(8, 30, DISP_W - 8, 30, CLR_BLACK);

#if DISPLAY_SIZE == 29
        // ---- 2.9" layout  (296 × 128, landscape) ----
        // Three compact rows
        display.setFont(&FreeMonoBold9pt7b);
        int16_t col1 = 10, col2 = 160, rowH = 22, startY = 58;
        drawTollRow("CHT (Red)",  tolls.cht, col1, col2, startY);
        drawTollRow("EHC (East)", tolls.ehc, col1, col2, startY + rowH);
        drawTollRow("WHC (West)", tolls.whc, col1, col2, startY + rowH * 2);

        // Footer
        display.setFont(&FreeMonoBold9pt7b);
        String footer = "Updated " + updatedAt;
        display.setCursor(8, DISP_H - 6);
        display.print(footer);

#elif DISPLAY_SIZE == 42
        // ---- 4.2" layout  (400 × 300, landscape) ----
        display.setFont(&FreeMonoBold18pt7b);
        int16_t col1 = 14, col2 = 240, rowH = 52, startY = 90;

        drawTollRow("CHT (Red)",  tolls.cht, col1, col2, startY);
        drawTollRow("EHC (East)", tolls.ehc, col1, col2, startY + rowH);
        drawTollRow("WHC (West)", tolls.whc, col1, col2, startY + rowH * 2);

        // Divider above footer
        display.drawLine(8, DISP_H - 36, DISP_W - 8, DISP_H - 36, CLR_BLACK);

        display.setFont(&FreeMonoBold9pt7b);
        String footer = "Private car  |  Updated " + updatedAt;
        drawCenteredText(footer.c_str(), DISP_W / 2, DISP_H - 14);

#elif DISPLAY_SIZE == 75
        // ---- 7.5" layout  (800 × 480, landscape) ----
        display.setFont(&FreeMonoBold18pt7b);
        int16_t col1 = 30, col2 = 520, rowH = 90, startY = 130;

        drawTollRow("CHT  Cross-Harbour", tolls.cht, col1, col2, startY);
        drawTollRow("EHC  Eastern",       tolls.ehc, col1, col2, startY + rowH);
        drawTollRow("WHC  Western",       tolls.whc, col1, col2, startY + rowH * 2);

        display.drawLine(20, DISP_H - 50, DISP_W - 20, DISP_H - 50, CLR_BLACK);

        display.setFont(&FreeMonoBold12pt7b);
        String footer = "Private car rate  |  Last updated " + updatedAt;
        drawCenteredText(footer.c_str(), DISP_W / 2, DISP_H - 20);
#endif

        // ---- Error banner if data is stale ------------------
        if (!tolls.valid) {
            display.setFont(&FreeMonoBold9pt7b);
            display.setCursor(DISP_W - 90, 22);
            display.print("[offline]");
        }

    } while (display.nextPage());
}

// =============================================================
//  showBootScreen()
//  Displayed briefly while connecting to WiFi / fetching data.
// =============================================================
void showBootScreen() {
    display.setFullWindow();
    display.firstPage();
    do {
        display.fillScreen(CLR_WHITE);
        display.setFont(&FreeMonoBold12pt7b);
        drawCenteredText("TollWatch", DISP_W / 2, DISP_H / 2 - 10);
        display.setFont(&FreeMonoBold9pt7b);
        drawCenteredText("Connecting...", DISP_W / 2, DISP_H / 2 + 16);
    } while (display.nextPage());
}
