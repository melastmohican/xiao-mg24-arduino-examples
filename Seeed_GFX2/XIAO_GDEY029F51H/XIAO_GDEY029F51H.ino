/*****************************************************************************
* | File        :   XIAO_GDEY029F51H.ino
* | Function    :   Drive the GDEY029F51H 2.9" 4-color e-Paper with Seeed_GFX2
* | Info        :
*----------------
* Seeed_GFX2 (https://github.com/Seeed-Studio/Seeed_GFX2) with its stock
* Driver_JD79667 and Board_XIAO_ePaper_Driver (RST D0, CS D1, BUSY D2,
* DC D3, SCK D8, MOSI D10).
*
* Seeed_GFX2 ships Config_Seeed_ePaper_2inch9_BWRY_JD79667 for 128x296,
* not 168x384, so this sketch defines Config_GDEY029F51H_BWRY_JD79667
* locally with width=168, height=384. Driver_JD79667's default waveform
* profile (kJD79667DefaultFull in seeed_ep.inl) uses the dynamic
* EPaperWaveformToken::Resolution token for TRES (0x61), so it emits
* 0x00, 0xA8, 0x01, 0x80 (168x384) without modifying the library.
*
* Install: clone Seeed_GFX2 into the Arduino libraries folder.
* Board : SiliconLabs:silabs:xiao_mg24:protocol_stack=none
******************************************************************************/
#include <Seeed_GFX.h>
#include "board/boards/XIAO_ePaper_Boards.h"
#include "driver/epaper/Driver_JD79667.h"
#include "panel/Panel_EPaper.h"

// Native raster is 168x384 (rotation 0 = portrait).
// Rotation 1 gives 384x168 landscape; use 3 if the mounting is upside down.
#define EPD_ROTATION 1

struct Config_GDEY029F51H_BWRY_JD79667 {
  using Driver = Driver_JD79667;
  using Panel  = Panel_EPaper;
  static constexpr uint16_t width      = 168;
  static constexpr uint16_t height     = 384;
  static constexpr uint8_t  colorDepth = 4;
  static constexpr PanelMode panelMode() { return PanelMode::BWRY; }
};

Seeed_GFX display;

void showResult(const GfxResult& result) {
  if (!result) {
    Serial.println(result.message);
  }
}

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000) {
    delay(10);
  }
  Serial.println();
  Serial.println(F("GDEY029F51H 2.9\" 4-color on Seeed_GFX2 / JD79667"));

  if (!display.begin<Board_XIAO_ePaper_Driver,
                     Config_GDEY029F51H_BWRY_JD79667>()) {
    Serial.println(display.lastResult().message);
    return;
  }
  display.setRotation(EPD_ROTATION);

  const int16_t w = display.width();
  const int16_t h = display.height();
  Serial.printf("Panel reports %d x %d\r\n", w, h);

  display.fillScreen(TFT_WHITE);
  display.drawRect(0, 0, w, h, TFT_BLACK);

  // Top banner
  display.fillRect(0, 0, w, 28, TFT_RED);
  display.setTextColor(TFT_WHITE);
  display.setTextSize(2);
  display.drawCentreString("XIAO MG24 + Seeed_GFX2", w / 2, 6, 1);

  // Subtitle
  display.setTextColor(TFT_BLACK);
  display.setTextSize(1);
  display.drawCentreString("GDEY029F51H 2.9\" 4-color  |  384x168  |  JD79667", w / 2, 34, 1);
  display.drawFastHLine(10, 46, w - 20, TFT_BLACK);

  // 4 native color swatches (left side)
  const uint16_t colors[4] = { TFT_BLACK, TFT_WHITE, TFT_RED, TFT_YELLOW };
  const char* names[4]     = { "BLK", "WHT", "RED", "YEL" };
  const int16_t sw = 52, sh = 48, gap = 8;
  const int16_t startX = 12, sy = 56;
  for (int i = 0; i < 4; i++) {
    int16_t sx = startX + i * (sw + gap);
    display.fillRect(sx, sy, sw, sh, colors[i]);
    display.drawRect(sx, sy, sw, sh, TFT_BLACK);
    display.setTextColor(TFT_BLACK);
    display.setTextSize(1);
    display.drawCentreString(names[i], sx + sw / 2, sy + sh + 4, 1);
  }

  // Concentric shapes (right side)
  display.drawCircle(292, 84, 28, TFT_BLACK);
  display.fillCircle(292, 84, 21, TFT_RED);
  display.fillCircle(292, 84, 13, TFT_YELLOW);
  display.fillCircle(292, 84, 5,  TFT_BLACK);

  display.fillTriangle(326, 112, 350, 58, 374, 112, TFT_YELLOW);
  display.drawTriangle(326, 112, 350, 58, 374, 112, TFT_BLACK);
  display.fillTriangle(338, 108, 350, 78, 362, 108, TFT_RED);

  // Bottom banner
  display.fillRect(10, h - 28, w - 20, 22, TFT_BLACK);
  display.setTextColor(TFT_YELLOW);
  display.setTextSize(2);
  display.drawCentreString("Hello World", w / 2, h - 25, 1);

  Serial.println(F("Refreshing (~16s)..."));
  uint32_t t0 = millis();
  showResult(display.refresh());
  Serial.printf("Done in %lu ms.\r\n", (unsigned long)(millis() - t0));
}

void loop() {
  delay(1000);
}
