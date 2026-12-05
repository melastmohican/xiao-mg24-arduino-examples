/*****************************************************************************
* | File        :   XIAO_GDEY075T7.ino
* | Function    :   Drive the GDEY075T7 7.5" e-Paper with Seeed_GFX2
* | Info        :
*----------------
* Seeed_GFX2 (https://github.com/Seeed-Studio/Seeed_GFX2, commit 9823dae) with
* its stock 800x480 UC8179 panel config and XIAO ePaper Driver Board config
* (RST D0, CS D1, BUSY D2, DC D3, SCK D8, MOSI D10). Based on the library's
* "ePaper Breakout Board for XIAO / 7.5-inch ePaper - Monochrome" HelloWorld,
* which uses a different board config (BUSY on D5).
*
* Unit used: Seeed Studio 104990861, a SeekInk/HINK T075A04 module
* (HINK-T075A04-A0), treated as an alias of GDEY075T7.
*
* NOTE: for 800x480 UC8179 panels, refresh() does not use the panel's factory
* waveform. The library loads its own waveform tables, drive voltages and VCOM
* (0x16) before every refresh (Driver_UC8179::initFast).
*
* Install: clone Seeed_GFX2 into the Arduino libraries folder.
* Board : SiliconLabs:silabs:xiao_mg24:protocol_stack=none
******************************************************************************/
#include <Seeed_GFX.h>
#include "board/boards/XIAO_ePaper_Boards.h"
#include "panel/configs/Seeed_Panel_Configs.h"
#include "driver/epaper/Driver_UC8179.h"
#include "panel/Panel_EPaper.h"

// Native landscape is rotation 0 (800x480). Use 2 if the mounting is upside down.
#define EPD_ROTATION 0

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
  Serial.println(F("GDEY075T7 7.5\" on Seeed_GFX2 / UC8179"));

  if (!display.begin<Board_XIAO_ePaper_Driver,
                     Config_Seeed_ePaper_7inch5_BW_UC8179>()) {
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
  display.fillRect(0, 0, w, 86, TFT_BLACK);
  display.setTextColor(TFT_WHITE);
  display.setTextSize(4);
  display.drawCentreString("XIAO MG24 + Seeed_GFX2", w / 2, 28, 1);

  // Subtitle
  display.setTextColor(TFT_BLACK);
  display.setTextSize(3);
  display.drawCentreString("GDEY075T7 7.5\" monochrome ePaper", w / 2, 130, 1);
  display.setTextSize(2);
  display.drawCentreString("800 x 480  |  UC8179  |  1 bpp", w / 2, 180, 1);

  // Shapes
  display.drawCircle(120, 320, 55, TFT_BLACK);
  display.fillCircle(120, 320, 24, TFT_BLACK);
  display.drawRect(230, 265, 140, 110, TFT_BLACK);
  display.fillRect(270, 290, 60, 60, TFT_BLACK);
  display.drawTriangle(430, 265, 560, 265, 495, 385, TFT_BLACK);
  display.fillTriangle(430, 385, 560, 385, 495, 290, TFT_BLACK);
  for (int i = 0; i < 90; i += 9) {
    display.drawLine(620 + i, 385, 620, 385 - i, TFT_BLACK);
  }

  // Bottom banner
  display.fillRect(16, h - 56, w - 32, 42, TFT_BLACK);
  display.setTextColor(TFT_WHITE);
  display.setTextSize(4);
  display.drawCentreString("Hello World", w / 2, h - 50, 1);

  Serial.println(F("Refreshing..."));
  showResult(display.refresh());
  Serial.println(F("Done."));
}

void loop() {
  delay(1000);
}
