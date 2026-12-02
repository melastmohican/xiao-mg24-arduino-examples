/*****************************************************************************
* | File        :   XIAO_GDEM0213B74.ino
* | Function    :   Drive the Good Display GDEM0213B74 with Adafruit_EPD
* | Info        :
*----------------
* Drives the Good Display GDEM0213B74 (250x122, black/white, SSD1680Z8) through
* Adafruit_EPD's stock ThinkInk_213_Mono_B74 class. That name is a typedef for
* ThinkInk_213_Mono_BN, the class Adafruit ships for this glass (the rear sticker
* on the panel reads 0213BN-B74-...), so no in-sketch panel class is needed.
*
* The stock class uses Adafruit_SSD1680's default RAM column offset of 1 byte
* (8 pixels). Good Display's own sample starts at column 0. Each screen below
* draws a one-pixel border around the whole display: if the picture is shifted
* sideways by 8 pixels, the border will be cut off on one side and this is the
* reason. ThinkInk_213_Mono_GDEY0213B74 sets _xram_offset = 0 and is the fix.
*
* Adafruit_EPD's SSD1680 class has no partial-refresh path, so this sketch shows
* full refreshes only. For fast and partial refresh use good_display/GDEM0213B74/.
*
* Board       :   SiliconLabs:silabs:xiao_mg24:protocol_stack=none
* Panel       :   Good Display GDEM0213B74, 250x122, SSD1680Z8 controller
* Connection  :   Seeed ePaper Driver Board for XIAO v2, 24-pin FPC connector
*                 https://wiki.seeedstudio.com/xiao_eink_expansion_board_v2/
*
* Pinout:
*   RST  -> D0
*   CS   -> D1
*   BUSY -> D2  (Active HIGH on SSD1680: 1 = busy, 0 = idle)
*   DC   -> D3
*   SCK  -> D8
*   MOSI -> D10
******************************************************************************/
#include "Adafruit_ThinkInk.h"

// Pin mapping fixed by Seeed ePaper Driver Board v2
#define EPD_RESET   D0
#define EPD_CS      D1
#define EPD_BUSY    D2
#define EPD_DC      D3
#define SRAM_CS     -1    // No external SRAM chip, use MCU RAM
#define EPD_SPI     &SPI

// The stock class calls setRotation(0), which gives the native 250 x 122 landscape.
ThinkInk_213_Mono_B74 display(EPD_DC, EPD_RESET, EPD_CS, SRAM_CS, EPD_BUSY, EPD_SPI);

// Print text horizontally centered on the display at the given top-left y,
// using the current text size (measured, not hard-coded).
void printCentered(const char* text, int16_t y)
{
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(text, 0, y, &x1, &y1, &w, &h);
  display.setCursor((display.width() - w) / 2 - x1, y);
  display.print(text);
}

// Print text centered on column cx.
void printCenteredAt(const char* text, int16_t cx, int16_t y)
{
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(text, 0, y, &x1, &y1, &w, &h);
  display.setCursor(cx - w / 2 - x1, y);
  display.print(text);
}

// Fake gray on a black/white panel: level 1 = 25% black, 2 = 50%, 3 = 75%.
void fillDithered(int16_t x, int16_t y, int16_t w, int16_t h, uint8_t level)
{
  for (int16_t j = 0; j < h; j++) {
    for (int16_t i = 0; i < w; i++) {
      bool black;
      switch (level) {
        case 1:  black = ((i & 1) == 0) && ((j & 1) == 0); break;
        case 2:  black = ((i + j) & 1) == 0;               break;
        default: black = !(((i & 1) == 0) && ((j & 1) == 0)); break;
      }
      if (black) display.drawPixel(x + i, y + j, EPD_BLACK);
    }
  }
}

void setup()
{
  Serial.begin(115200);
  // Serial is EUSART0 bridged through the on-board CMSIS-DAP chip, so the wait is bounded.
  while (!Serial && millis() < 3000) {
    delay(10);
  }
  Serial.println();
  Serial.println(F("=================================================="));
  Serial.println(F(" Adafruit_EPD: GDEM0213B74 on XIAO MG24           "));
  Serial.println(F("=================================================="));

  display.begin(THINKINK_MONO);

  const int W = display.width();    // 250
  const int H = display.height();   // 122
  Serial.print(F("Panel reports "));
  Serial.print(W);
  Serial.print(F(" x "));
  Serial.println(H);

  // ---------------- Screen 1: banner, typography, gray swatches ----------------
  Serial.println(F("Screen 1: Banner, typography and dithered swatches"));
  display.clearBuffer();
  display.drawRect(0, 0, W, H, EPD_BLACK);   // border: shows any sideways shift

  display.fillRect(0, 0, W, 26, EPD_BLACK);
  display.setTextColor(EPD_WHITE);
  display.setTextSize(2);
  printCentered("GDEM0213B74", 5);

  display.setTextColor(EPD_BLACK);
  display.setTextSize(1);
  printCentered("2.13\" 250 x 122 Mono, SSD1680Z8", 34);
  printCentered("Adafruit_EPD ThinkInk_213_Mono_B74", 46);
  printCentered("Seeed XIAO MG24 + ePaper Board v2", 58);

  display.setTextSize(2);
  printCentered("Hello e-Paper", 70);

  const char* labels[5] = {"0%", "25%", "50%", "75%", "100%"};
  const int sw = 40, gap = 8, sh = 14;
  const int sx = (W - (5 * sw + 4 * gap)) / 2;
  const int sy = 92;
  display.setTextSize(1);
  for (int i = 0; i < 5; i++) {
    int x = sx + i * (sw + gap);
    if (i == 4) display.fillRect(x, sy, sw, sh, EPD_BLACK);
    else if (i > 0) fillDithered(x, sy, sw, sh, i);
    display.drawRect(x, sy, sw, sh, EPD_BLACK);
    printCenteredAt(labels[i], x + sw / 2, sy + sh + 3);
  }

  Serial.println(F("Refreshing (full update)..."));
  display.display();
  delay(5000);

  // ---------------- Screen 2: geometry and patterns ----------------
  Serial.println(F("Screen 2: Geometry and patterns"));
  display.clearBuffer();
  display.drawRect(0, 0, W, H, EPD_BLACK);   // border: shows any sideways shift

  display.fillRect(0, 0, W, 22, EPD_BLACK);
  display.setTextColor(EPD_WHITE);
  display.setTextSize(2);
  printCentered("Geometry", 4);

  display.setTextColor(EPD_BLACK);
  // concentric circles
  display.drawCircle(32, 62, 22, EPD_BLACK);
  display.fillCircle(32, 62, 14, EPD_BLACK);
  display.fillCircle(32, 62, 6, EPD_WHITE);

  // rounded rectangles
  display.drawRoundRect(68, 38, 50, 44, 6, EPD_BLACK);
  display.fillRoundRect(73, 43, 40, 34, 4, EPD_BLACK);

  // triangles
  display.drawTriangle(130, 82, 152, 38, 174, 82, EPD_BLACK);
  display.fillTriangle(136, 78, 152, 46, 168, 78, EPD_BLACK);

  // dithered panel with a border
  fillDithered(186, 38, 52, 44, 2);
  display.drawRect(186, 38, 52, 44, EPD_BLACK);

  // line pattern across the bottom
  for (int x = 10; x < W - 10; x += 4) {
    display.drawFastVLine(x, 94, 10, EPD_BLACK);
  }
  display.setTextSize(1);
  printCentered("Full refresh via Adafruit_EPD display()", 108);

  Serial.println(F("Refreshing (full update)..."));
  display.display(true);   // true = power down (deep sleep) afterwards

  Serial.println(F("Done - display left on the geometry screen."));
}

void loop()
{
  // Halt execution
}
