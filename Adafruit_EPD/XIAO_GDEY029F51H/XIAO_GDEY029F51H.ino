/*****************************************************************************
* | File        :   XIAO_GDEY029F51H.ino
* | Function    :   Drive Good Display GDEY029F51H with Adafruit_EPD
* | Info        :
*----------------
* Drives the Good Display GDEY029F51H (384x168 landscape, 168x384 native,
* 4-color: Black, White, Yellow, Red) via Adafruit_EPD.
*
* The panel uses a JD79667 controller, which Adafruit_EPD supports through
* Adafruit_JD79667, but Adafruit's only JD79667 ThinkInk panel class is for
* the 3.52" 180x384 AJHE5 panel (its default init hardcodes TRES 180x384).
* This sketch defines ThinkInk_290_Quadcolor_GDEY029F51H locally with
* (168, 384) and the init table from Good Display's AU-GDEY029F51H-20230712
* sample (TRES 168x384), leaving stock Adafruit_EPD unmodified.
*
* The native raster is 168 x 384 (a multiple of 8, so no padding is needed).
* Rotation 1 gives the 384 x 168 landscape view used below.
*
* Board       :   SiliconLabs:silabs:xiao_mg24:protocol_stack=none
* Panel       :   Good Display GDEY029F51H, 168x384, JD79667 controller
* Connection  :   Seeed ePaper Driver Board for XIAO v2, 24-pin FPC connector
*                 https://wiki.seeedstudio.com/xiao_eink_expansion_board_v2/
*
* Pinout:
*   RST  -> D0
*   CS   -> D1
*   BUSY -> D2  (Active LOW on JD79667: 0 = busy, 1 = ready/idle)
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

// Native raster is 168x384; rotation 1 = 384x168 landscape, 3 = same rotated 180 degrees.
#define DEMO_ROTATION 1

// JD79667 init sequence from Good Display's GDEY029F51H sample, expressed as an
// Adafruit_EPD command list: {command, arg_count, args...}, {0xFF, delay_ms},
// terminated by 0xFE. Identical to Adafruit_JD79667's default table except
// TRES (0x61) is 168x384 (0x00, 0xA8, 0x01, 0x80) instead of 180x384.
static const uint8_t gdey029f51h_init_code[] = {
    0xFF, 10,
    0x4D, 1, 0x78,
    0x00, 2, 0x0F, 0x29,                               // PSR
    0x01, 2, 0x07, 0x00,                               // PWRR
    0x03, 3, 0x10, 0x54, 0x44,                         // POFS
    0x06, 7, 0x05, 0x00, 0x3F, 0x0A, 0x25, 0x12, 0x1A, // BTST_P
    0x50, 1, 0x37,                                     // CDI
    0x60, 2, 0x02, 0x02,                               // TCON
    0x61, 4, 0x00, 0xA8, 0x01, 0x80,                   // TRES: 168 x 384
    0xE7, 1, 0x1C,
    0xE3, 1, 0x22,
    0xB4, 1, 0xD0,
    0xB5, 1, 0x03,
    0xE9, 1, 0x01,
    0x30, 1, 0x08,                                     // PLL
    0x04, 0,                                           // POWER_ON
    0xFE
};

class ThinkInk_290_Quadcolor_GDEY029F51H : public Adafruit_JD79667 {
 public:
  ThinkInk_290_Quadcolor_GDEY029F51H(int16_t DC, int16_t RST, int16_t CS,
                                     int16_t SRCS, int16_t BUSY = -1,
                                     SPIClass *spi = &SPI)
      : Adafruit_JD79667(168, 384, DC, RST, CS, SRCS, BUSY, spi) {}

  void begin(thinkinkmode_t mode = THINKINK_QUADCOLOR) {
    Adafruit_JD79667::begin(true);

    inkmode = mode;
    _epd_init_code = gdey029f51h_init_code;
    default_refresh_delay = 16000;
    setRotation(DEMO_ROTATION);
    powerDown();
  }
};

ThinkInk_290_Quadcolor_GDEY029F51H display(EPD_DC, EPD_RESET, EPD_CS, SRAM_CS,
                                          EPD_BUSY, EPD_SPI);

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

void setup()
{
  Serial.begin(115200);
  while (!Serial && millis() < 3000) {
    delay(10);
  }
  Serial.println();
  Serial.println(F("=================================================="));
  Serial.println(F(" Adafruit_EPD: GDEY029F51H on XIAO MG24           "));
  Serial.println(F("=================================================="));

  display.begin();

  Serial.print(F("Panel reports "));
  Serial.print(display.width());
  Serial.print(F(" x "));
  Serial.println(display.height());

  Serial.println(F("Drawing test graphics in buffer..."));
  display.clearBuffer();

  const int W = display.width();    // 384 in landscape
  const int H = display.height();   // 168 in landscape

  // Outer 1-pixel border
  display.drawRect(0, 0, W, H, EPD_BLACK);

  // Top header banner
  display.fillRect(0, 0, W, 28, EPD_RED);
  display.setTextColor(EPD_WHITE);
  display.setTextSize(2);
  printCentered("2.9\" GDEY029F51H 4-COLOR", 6);

  // Quad-color text lines
  display.setTextSize(1);
  display.setTextColor(EPD_BLACK);
  display.setCursor(14, 40);
  display.print("BLACK:  Primary Text (384x168)");

  display.setTextColor(EPD_RED);
  display.setCursor(14, 54);
  display.print("RED:    Alerts & Highlights");

  display.setTextColor(EPD_YELLOW);
  display.setCursor(14, 68);
  display.print("YELLOW: Warnings & Accents");

  display.drawFastHLine(14, 84, W - 28, EPD_BLACK);

  // 4 color swatches
  const uint16_t swColors[] = {EPD_BLACK, EPD_WHITE, EPD_RED, EPD_YELLOW};
  const char* swNames[] = {"BLK", "WHT", "RED", "YEL"};
  const int sw = 56, sh = 36, gap = 8;
  const int sx = 14;
  const int sy = 96;

  for (int i = 0; i < 4; i++) {
    int x = sx + i * (sw + gap);
    display.fillRoundRect(x, sy, sw, sh, 4, swColors[i]);
    display.drawRoundRect(x, sy, sw, sh, 4, EPD_BLACK);
    display.setTextColor(swColors[i] == EPD_BLACK || swColors[i] == EPD_RED ? EPD_WHITE : EPD_BLACK);
    int16_t x1, y1; uint16_t tw, th;
    display.getTextBounds(swNames[i], 0, 0, &x1, &y1, &tw, &th);
    display.setCursor(x + (sw - tw) / 2 - x1, sy + (sh - th) / 2 - y1);
    display.print(swNames[i]);
  }

  // Concentric geometric shapes, right of the text lines
  display.drawCircle(232, 58, 22, EPD_BLACK);
  display.fillCircle(232, 58, 16, EPD_RED);
  display.fillCircle(232, 58, 9, EPD_YELLOW);

  display.drawRect(278, 36, 86, 42, EPD_RED);
  display.fillRect(284, 42, 74, 30, EPD_YELLOW);
  display.fillRect(298, 50, 46, 14, EPD_BLACK);

  display.fillTriangle(W - 92, 134, W - 56, 94, W - 20, 134, EPD_RED);
  display.drawTriangle(W - 92, 134, W - 56, 94, W - 20, 134, EPD_BLACK);

  // Footer status bar
  display.fillRect(1, H - 18, W - 2, 17, EPD_BLACK);
  display.setTextColor(EPD_YELLOW);
  display.setCursor(10, H - 13);
  display.print("Adafruit_EPD + JD79667  |  XIAO MG24");

  Serial.println(F("Sending image buffer to display (refresh ~16s)..."));
  display.display();

  Serial.println(F("Powering down display..."));
  display.powerDown();

  Serial.println(F("Demo completed successfully."));
}

void loop()
{
  // Halt execution
}
