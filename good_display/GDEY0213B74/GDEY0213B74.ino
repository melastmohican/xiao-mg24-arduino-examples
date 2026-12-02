/*****************************************************************************
* | File        :   GDEY0213B74.ino
* | Function    :   2.13inch e-paper demo - 250x122, black/white, fast + partial refresh
* | Info        :
*----------------
* Good Display official GDEY0213B74 sample (AU-GDEY0213B74-2FP-20230712, SSD1680Z8
* controller), adapted to run on the Seeed Studio XIAO MG24 with the panel seated
* in the Seeed Studio ePaper Driver Board for XIAO v2 24-pin FPC connector.
*
* Board       :   SiliconLabs:silabs:xiao_mg24:protocol_stack=none
* Panel       :   Good Display GDEY0213B74, 250x122 (128x250 RAM), SSD1680Z8
* Connection  :   Seeed ePaper Driver Board for XIAO v2, 24-pin FPC connector
*                 https://wiki.seeedstudio.com/xiao_eink_expansion_board_v2/
*
* Pinout:
*   RST  -> D0
*   CS   -> D1
*   BUSY -> D2  (Active HIGH on SSD1680Z8: 1 = busy, 0 = idle)
*   DC   -> D3
*   SCK  -> D8
*   MOSI -> D10
*
* Changes from the Good Display original:
*  - Display_EPD_W21_spi.h/.cpp: pins mapped to the Seeed driver board's XIAO pins.
*  - Display_EPD_W21.cpp: Epaper_READBUSY() uses a 40s timeout. Every init, update,
*    partial-window and image sequence is the vendor's, unchanged.
*  - SPI transaction is opened once with 4 MHz clock and left open, avoiding the
*    Silabs FreeRTOS mutex deadlock (the original called beginTransaction() before begin()).
*  - Serial progress messages; the demo ends in while(1), as in the original.
*  - EPD_USE_180_ROTATION selects Good Display's 180-degree init for the full-screen
*    and partial steps (the original has this as a disabled #if 0 block).
******************************************************************************/
#include <SPI.h>
#include "Display_EPD_W21_spi.h"
#include "Display_EPD_W21.h"
#include "Ap_29demo.h"

// Set to 1 if your physical mounting requires Good Display's 180-degree rotation.
// Default 0 matches Good Display standard orientation.
#define EPD_USE_180_ROTATION 0

#if EPD_USE_180_ROTATION
#define EPD_Init_Mode() EPD_HW_Init_180()
#else
#define EPD_Init_Mode() EPD_HW_Init()
#endif

void setup() {
  Serial.begin(115200);
  // Serial is EUSART0 bridged through the on-board CMSIS-DAP chip, so the wait is bounded.
  while (!Serial && millis() < 3000) {
    delay(10);
  }
  Serial.println(F("=================================================="));
  Serial.println(F(" Good Display GDEY0213B74 Official Sample"));
  Serial.println(F(" XIAO MG24 + Seeed ePaper Driver Board v2"));
  Serial.println(F("=================================================="));

  pinMode(EPD_BUSY_PIN, INPUT);
  pinMode(EPD_RST_PIN,  OUTPUT);
  pinMode(EPD_DC_PIN,   OUTPUT);
  pinMode(EPD_CS_PIN,   OUTPUT);

  EPD_SPI_PORT.begin();
  EPD_SPI_PORT.beginTransaction(SPISettings(4000000, MSBFIRST, SPI_MODE0));
}

void loop() {
  unsigned char i;

  Serial.println(F("1. Full screen clear (white)..."));
  EPD_Init_Mode();
  EPD_WhiteScreen_White();
  EPD_DeepSleep();
  delay(2000);

  Serial.println(F("2. Full screen update: gImage_1 (~3s)..."));
  EPD_Init_Mode();
  EPD_WhiteScreen_ALL(gImage_1);
  EPD_DeepSleep();
  delay(2000);

  Serial.println(F("3. Fast refresh 1 (~1.5s): gImage_1, then gImage_2..."));
  EPD_HW_Init_Fast();
  EPD_WhiteScreen_ALL_Fast(gImage_1);
  EPD_DeepSleep();
  delay(2000);
  EPD_HW_Init_Fast();
  EPD_WhiteScreen_ALL_Fast(gImage_2);
  EPD_DeepSleep();
  delay(2000);

  Serial.println(F("4. Fast refresh 2 (~1s): gImage_1, then gImage_2..."));
  EPD_HW_Init_Fast2();
  EPD_WhiteScreen_ALL_Fast2(gImage_1);
  EPD_DeepSleep();
  delay(1000);
  EPD_HW_Init_Fast2();
  EPD_WhiteScreen_ALL_Fast2(gImage_2);
  EPD_DeepSleep();
  delay(1000);

  Serial.println(F("5. Partial update clock (6 ticks)..."));
  EPD_Init_Mode();
  EPD_SetRAMValue_BaseMap(gImage_basemap);
  for (i = 0; i < 6; i++)
    EPD_Dis_Part_Time(32, 60 + 32 * 0, Num[i],        // x-A,y-A,DATA-A
                      32, 60 + 32 * 1, Num[0],        // x-B,y-B,DATA-B
                      32, 60 + 32 * 2, gImage_numdot, // x-C,y-C,DATA-C
                      32, 60 + 32 * 3, Num[0],        // x-D,y-D,DATA-D
                      32, 60 + 32 * 4, Num[1], 32, 64); // x-E,y-E,DATA-E,Resolution 32*64
  EPD_DeepSleep();
  delay(2000);

  Serial.println(F("6. Final clear and deep sleep..."));
  EPD_Init_Mode();
  EPD_WhiteScreen_White();
  EPD_DeepSleep();

  Serial.println(F("Demo completed."));
  while (1) {
    delay(1000);
  }
}
