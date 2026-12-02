/*****************************************************************************
* | File        :   Waveshare_2in13_V4.ino
* | Function    :   2.13inch e-Paper HAT (V4) demo - 250x122, black/white, fast + full refresh
* | Info        :
*----------------
* Adapted from Waveshare's official Arduino demo (waveshareteam/e-Paper,
* Arduino/epd2in13_V4) to run on the Seeed Studio XIAO MG24 with the panel seated
* in the Seeed Studio ePaper Driver Board for XIAO v2 24-pin FPC connector.
*
* Board       :   SiliconLabs:silabs:xiao_mg24:protocol_stack=none
* Panel       :   Waveshare 2.13inch e-Paper (V4), 250x122, SSD1680Z8. Same
*                 geometry, outline and init commands as Good Display GDEM0213B74.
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
*
* Adaptations:
*  - epdif.h/.cpp: pins mapped to the Seeed driver board's XIAO pinout, the PWR_PIN
*    power gate removed (the board has none).
*  - epdif.cpp: the SPI transaction is opened once, on the first IfInit() call,
*    because Epd::Init() calls IfInit() on every FAST/FULL/PART init and a second
*    beginTransaction() would deadlock on the Silicon Labs core.
*  - epd2in13_V4.cpp: WaitUntilIdle() guarded with a 40-second timeout. Every
*    command, data and delay sequence is Waveshare's, unchanged.
*  - Serial at 115200 baud with bounded wait.
******************************************************************************/
#include <SPI.h>
#include "epd2in13_V4.h"
#include "epdpaint.h"
#include "imagedata.h"

#define COLORED     0
#define UNCOLORED   1

/**
  * Due to RAM not enough in Arduino UNO, a frame buffer is not allowed.
  * In this case, a smaller image buffer is allocated and you have to 
  * update a partial display several times.
  * 1 byte = 8 pixels, therefore you have to set 8*N pixels at a time.
  */
unsigned char image[1050];
Paint paint(image, 0, 0);
Epd epd;

void setup()
{
  Serial.begin(115200);
  // Serial is EUSART0 bridged through the on-board CMSIS-DAP chip, so the wait is bounded.
  while (!Serial && millis() < 3000) {
    delay(10);
  }
  Serial.println();
  Serial.println(F("=================================================="));
  Serial.println(F(" Waveshare 2.13inch e-Paper V4 on XIAO MG24        "));
  Serial.println(F("=================================================="));

  Serial.println("epd FAST");
  epd.Init(FAST);
  epd.Display_Fast(IMAGE_DATA);
  delay(2000);

#if 1
  Serial.println("epd FULL");
  epd.Init(FULL);
  Paint paint(image, epd.bufwidth*8, epd.bufheight);    //width should be the multiple of 8

  paint.Clear(UNCOLORED);
  paint.DrawStringAt(8, 2, "e-Paper Demo", &Font12, COLORED);
  paint.DrawStringAt(8, 20, "Hello world", &Font12, COLORED);
  epd.Display1(image);//1

  paint.Clear(UNCOLORED);
  paint.DrawRectangle(2,2,50,50,COLORED);
  paint.DrawLine(2,2,50,50,COLORED);
  paint.DrawLine(2,50,50,2,COLORED);
  paint.DrawFilledRectangle(52,2,100,50,COLORED);
  paint.DrawLine(52,2,100,50,UNCOLORED);
  paint.DrawLine(100,2,52,50,UNCOLORED);
  epd.Display1(image);//2
  
  paint.Clear(UNCOLORED);
  paint.DrawCircle(25,25,20,COLORED);
  paint.DrawFilledCircle(75,25,20,COLORED);
  epd.Display1(image);//3
  
  paint.Clear(UNCOLORED);
  epd.Display1(image);//4

  delay(2000);

#else

  Serial.println("epd PART");
  epd.DisplayPartBaseImage(IMAGE_DATA);
  char i = 0;
  for (i = 0; i < 10; i++) {
    Serial.println("e-Paper PART IMAGE_DATA");
    epd.Init(PART);
    epd.DisplayPart(IMAGE_DATA);
    Serial.println("e-Paper PART Clear");
	  epd.Init(PART);
    epd.ClearPart();
    delay(2000);
  }

#endif

  epd.Init(FULL);
  Serial.println("e-Paper clear and sleep");
  epd.Clear();
  epd.Sleep();

}

void loop()
{

}
