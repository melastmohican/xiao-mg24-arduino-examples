// Demo.ino for GDEY029F51H on Seeed Studio XIAO MG24 + ePaper Driver Board v2
//
// Six-screen 4-color demo for Seeed Studio XIAO MG24 + ePaper Driver Board v2
//   - 2.9" 4-Color ePaper, 384 x 168 (168 x 384 native)
//   - Panel: GDEY029F51H (JD79667 driver, 4-color: Black, White, Red, Yellow)
//   - Driver in GxEPD2: stock GxEPD2_290c_GDEY029F51H
//   - Host MCU: XIAO MG24 (Silicon Labs EFR32MG24)
//   - Driver Board: Seeed Studio ePaper Driver Board for XIAO v2
//
// Pinout (from Seeed ePaper Driver Board v2 wiki):
//   https://wiki.seeedstudio.com/xiao_eink_expansion_board_v2/
//   RST  -> D0
//   CS   -> D1
//   BUSY -> D2  (Active LOW on JD79667: 0 = busy, 1 = ready/idle)
//   DC   -> D3
//   SCK  -> D8
//   MOSI -> D10
//

#include <SPI.h>
#include <GxEPD2_4C.h>
#include <Fonts/FreeMonoBold9pt7b.h>
#include <Fonts/FreeSansBold9pt7b.h>
#include <Fonts/FreeSans9pt7b.h>
#include <Fonts/FreeMono9pt7b.h>

// ===== Pin mapping for Seeed Studio ePaper Driver Board v2 =====
#define EPD_RST_PIN   D0
#define EPD_CS_PIN    D1
#define EPD_BUSY_PIN  D2
#define EPD_DC_PIN    D3
#define EPD_SCK_PIN   D8
#define EPD_MOSI_PIN  D10

// The stock class is 168 wide x 384 tall natively (rotation 0 = portrait).
// Rotation 1 gives 384x168 landscape; use 3 for the same view rotated 180 degrees.
// All screens below are laid out for the 384x168 landscape canvas.
#define DEMO_ROTATION 1

// ===== Display Constructor =====
// Display: 2.9" 4-color (168x384) with JD79667 driver; one full-height page (16,128 bytes)
GxEPD2_4C<GxEPD2_290c_GDEY029F51H, GxEPD2_290c_GDEY029F51H::HEIGHT> display(
  GxEPD2_290c_GDEY029F51H(EPD_CS_PIN, EPD_DC_PIN, EPD_RST_PIN, EPD_BUSY_PIN)
);

// Convenience color names for the GDEY029F51H 4-color palette
#define C_BLACK   GxEPD_BLACK
#define C_WHITE   GxEPD_WHITE
#define C_RED     GxEPD_RED
#define C_YELLOW  GxEPD_YELLOW

void showSplashScreen();
void showColorPalette();
void showColorTypography();
void showColorGeometry();
void showColorPatterns();
void showDashboard();

void setup()
{
  Serial.begin(115200);
  while (!Serial && millis() < 3000) {
    delay(10);
  }
  Serial.println();
  Serial.println(F("=================================================="));
  Serial.println(F(" GDEY029F51H 4-Color Demo (XIAO MG24 + ePaper v2) "));
  Serial.println(F("=================================================="));

  pinMode(EPD_RST_PIN, OUTPUT);
  pinMode(EPD_DC_PIN,  OUTPUT);
  pinMode(EPD_CS_PIN,  OUTPUT);

  SPI.begin();
  display.init(115200, true, 20, false);

  display.setRotation(DEMO_ROTATION);
  Serial.print(F("Display size: "));
  Serial.print(display.width());
  Serial.print(F("x"));
  Serial.println(display.height());
  Serial.println(F("Display initialized!"));
  Serial.println();

  const uint32_t PAGE_HOLD_MS = 5000;

  Serial.println(F("Screen 1: Splash"));
  showSplashScreen();
  delay(PAGE_HOLD_MS);

  Serial.println(F("Screen 2: Color Palette"));
  showColorPalette();
  delay(PAGE_HOLD_MS);

  Serial.println(F("Screen 3: Color Typography"));
  showColorTypography();
  delay(PAGE_HOLD_MS);

  Serial.println(F("Screen 4: Color Geometry"));
  showColorGeometry();
  delay(PAGE_HOLD_MS);

  Serial.println(F("Screen 5: Color Patterns"));
  showColorPatterns();
  delay(PAGE_HOLD_MS);

  Serial.println(F("Screen 6: Dashboard"));
  showDashboard();
  delay(PAGE_HOLD_MS);

  Serial.println(F("Demo complete. Hibernating display."));
  display.hibernate();
}

void loop()
{
  // Nothing to do in loop
}

// =====================================================================
// Helper: Draw centered text
// =====================================================================
void drawCenteredText(const char* text, int16_t y, const GFXfont* font)
{
  if (font) display.setFont(font);
  else display.setFont();
  int16_t tbx, tby; uint16_t tbw, tbh;
  display.getTextBounds(text, 0, 0, &tbx, &tby, &tbw, &tbh);
  display.setCursor((display.width() - tbw) / 2 - tbx, y);
  display.print(text);
}

// Helper: draw text centered inside a horizontal span [x, x+w)
void drawTextInSpan(const char* text, int16_t x, int16_t w, int16_t y, const GFXfont* font)
{
  if (font) display.setFont(font);
  else display.setFont();
  int16_t tbx, tby; uint16_t tbw, tbh;
  display.getTextBounds(text, 0, 0, &tbx, &tby, &tbw, &tbh);
  display.setCursor(x + (w - tbw) / 2 - tbx, y);
  display.print(text);
}

// =====================================================================
// Screen 1: Splash
// =====================================================================
void showSplashScreen()
{
  display.setRotation(DEMO_ROTATION);
  const uint16_t W = display.width();
  const uint16_t H = display.height();
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(C_WHITE);

    // Colorful top stripe: 4 native colors
    const int stripeH = 6, stripeY = 4;
    uint16_t colors[] = {C_RED, C_YELLOW, C_BLACK, C_RED};
    const int stripeW = (W - 12) / 4;
    for (int i = 0; i < 4; i++) {
      display.fillRect(6 + i * stripeW, stripeY, stripeW, stripeH, colors[i]);
    }

    display.drawRect(6, 14, W - 12, H - 28, C_BLACK);

    display.setTextColor(C_BLACK);
    drawCenteredText("XIAO MG24 + ePaper", 48, &FreeSansBold9pt7b);

    display.setTextColor(C_RED);
    drawCenteredText("Quad-Color e-Paper", 74, &FreeSansBold9pt7b);

    display.drawFastHLine(W / 4, 86, W / 2, C_YELLOW);
    display.drawFastHLine(W / 4, 87, W / 2, C_YELLOW);

    display.setTextColor(C_BLACK);
    drawCenteredText("GDEY029F51H (384x168)", 112, &FreeSans9pt7b);

    display.setTextColor(C_RED);
    drawCenteredText("JD79667  |  Seeed ePaper v2", 136, &FreeSans9pt7b);

    // Bottom colorful stripe
    uint16_t bottomColors[] = {C_BLACK, C_YELLOW, C_RED, C_BLACK};
    for (int i = 0; i < 4; i++) {
      display.fillRect(6 + i * stripeW, H - 10, stripeW, stripeH, bottomColors[i]);
    }
  } while (display.nextPage());
}

// =====================================================================
// Screen 2: Color Palette
// =====================================================================
void showColorPalette()
{
  display.setRotation(DEMO_ROTATION);
  const uint16_t W = display.width();
  const uint16_t H = display.height();
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(C_WHITE);

    // Header bar
    display.fillRect(0, 0, W, 24, C_BLACK);
    display.setTextColor(C_WHITE);
    drawCenteredText("4-Color Palette", 17, &FreeSansBold9pt7b);

    // 4 swatches across the width
    const uint16_t swatchColors[] = {C_BLACK, C_WHITE, C_RED, C_YELLOW};
    const char* names[] = {"BLACK", "WHITE", "RED", "YELLOW"};
    const int sw = 76, sh = 48, gap = 14;
    const int sx = (W - (4 * sw + 3 * gap)) / 2;
    const int sy = 30;

    for (int i = 0; i < 4; i++) {
      int x = sx + i * (sw + gap);
      display.fillRoundRect(x, sy, sw, sh, 5, swatchColors[i]);
      display.drawRoundRect(x, sy, sw, sh, 5, C_BLACK);
      display.setTextColor(swatchColors[i] == C_BLACK || swatchColors[i] == C_RED ? C_WHITE : C_BLACK);
      drawTextInSpan(names[i], x, sw, sy + 20, nullptr);
    }

    // Color combination badges
    const int row2Y = sy + sh + 8;
    uint16_t bgColors[] = {C_RED, C_YELLOW, C_BLACK, C_RED};
    uint16_t fgColors[] = {C_YELLOW, C_RED, C_WHITE, C_BLACK};
    for (int i = 0; i < 4; i++) {
      int x = sx + i * (sw + gap);
      display.fillRoundRect(x, row2Y, sw, 28, 5, bgColors[i]);
      display.fillCircle(x + sw / 2, row2Y + 14, 10, fgColors[i]);
    }

    // Full-width color bars at the bottom
    const int barY = row2Y + 36;
    uint16_t barColors[] = {C_BLACK, C_RED, C_YELLOW, C_WHITE};
    const int barW = W / 4;
    for (int i = 0; i < 4; i++) {
      display.fillRect(i * barW, barY, barW, H - barY, barColors[i]);
      if (barColors[i] == C_WHITE) {
        display.drawRect(i * barW, barY, barW, H - barY, C_BLACK);
      }
    }
  } while (display.nextPage());
}

// =====================================================================
// Screen 3: Color Typography
// =====================================================================
void showColorTypography()
{
  display.setRotation(DEMO_ROTATION);
  const uint16_t W = display.width();
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(C_WHITE);

    // Header bar
    display.fillRect(0, 0, W, 24, C_RED);
    display.setTextColor(C_WHITE);
    drawCenteredText("Color Typography", 17, &FreeSansBold9pt7b);

    int y = 52;
    display.setFont(&FreeSansBold9pt7b);

    display.setTextColor(C_BLACK);
    display.setCursor(16, y); display.print("Black");
    display.setTextColor(C_RED);
    display.setCursor(136, y); display.print("Red");

    // Yellow text inside a black box for contrast
    display.fillRect(244, y - 16, 120, 24, C_BLACK);
    display.setTextColor(C_YELLOW);
    drawTextInSpan("Yellow", 244, 120, y, &FreeSansBold9pt7b);

    y = 84;
    display.setFont(&FreeMonoBold9pt7b);
    display.setTextColor(C_RED);
    drawCenteredText("GDEY029F51H 168x384 JD79667", y, &FreeMonoBold9pt7b);

    y = 102;
    display.drawFastHLine(16, y, W - 32, C_BLACK);

    // Color text badges
    y = 114;
    const int bw = 168, bh = 34;
    display.fillRoundRect(16, y, bw, bh, 5, C_RED);
    display.setTextColor(C_WHITE);
    drawTextInSpan("White on Red", 16, bw, y + 22, &FreeSans9pt7b);

    display.fillRoundRect(W - 16 - bw, y, bw, bh, 5, C_BLACK);
    display.setTextColor(C_YELLOW);
    drawTextInSpan("Yellow on Black", W - 16 - bw, bw, y + 22, &FreeSans9pt7b);
  } while (display.nextPage());
}

// =====================================================================
// Screen 4: Color Geometry
// =====================================================================
void showColorGeometry()
{
  display.setRotation(DEMO_ROTATION);
  const uint16_t W = display.width();
  const uint16_t H = display.height();
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(C_WHITE);

    // Top header bar
    display.fillRect(0, 0, W, 22, C_BLACK);
    display.setTextColor(C_WHITE);
    drawCenteredText("Color Geometry", 16, &FreeSansBold9pt7b);

    // 1. Cascading rectangles
    uint16_t rcColors[] = {C_RED, C_YELLOW, C_BLACK};
    for (int i = 0; i < 3; i++) {
      display.fillRect(14 + i * 14, 34 + i * 14, 54, 34, rcColors[i]);
      display.drawRect(14 + i * 14, 34 + i * 14, 54, 34, C_BLACK);
    }

    // 2. Circles and triangles
    display.fillCircle(132, 52, 12, C_RED);    display.drawCircle(132, 52, 12, C_BLACK);
    display.fillCircle(162, 52, 12, C_YELLOW); display.drawCircle(162, 52, 12, C_BLACK);
    display.fillCircle(147, 72, 12, C_BLACK);

    display.fillTriangle(116, 124, 132, 94, 148, 124, C_RED);
    display.drawTriangle(116, 124, 132, 94, 148, 124, C_BLACK);
    display.fillTriangle(146, 124, 162, 94, 178, 124, C_YELLOW);
    display.drawTriangle(146, 124, 162, 94, 178, 124, C_BLACK);

    // 3. Concentric circles
    display.drawCircle(236, 78, 36, C_BLACK);
    display.fillCircle(236, 78, 26, C_RED);
    display.fillCircle(236, 78, 16, C_YELLOW);
    display.fillCircle(236, 78, 6,  C_BLACK);

    // 4. 2x2 color swatch grid
    const int gx = 298, gy = 46;
    display.fillRect(gx,      gy,      30, 30, C_RED);
    display.fillRect(gx + 34, gy,      30, 30, C_YELLOW);
    display.fillRect(gx,      gy + 34, 30, 30, C_BLACK);
    display.fillRect(gx + 34, gy + 34, 30, 30, C_WHITE);
    display.drawRect(gx + 34, gy + 34, 30, 30, C_BLACK);
    display.drawRect(gx - 4,  gy - 4,  72, 72, C_BLACK);

    // Footer label
    display.setTextColor(C_BLACK);
    drawCenteredText("GFX Primitives", H - 10, &FreeSans9pt7b);
  } while (display.nextPage());
}

// =====================================================================
// Screen 5: Color Patterns
// =====================================================================
void showColorPatterns()
{
  display.setRotation(DEMO_ROTATION);
  const uint16_t W = display.width();
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(C_WHITE);

    display.fillRect(0, 0, W, 24, C_RED);
    display.setTextColor(C_WHITE);
    drawCenteredText("Color Patterns", 17, &FreeSansBold9pt7b);

    const int bw = 64, bh = 64;
    const int gapX = (W - 4 * bw) / 5;  // even spacing across the width
    uint16_t pColors[] = {C_RED, C_YELLOW, C_BLACK, C_WHITE};
    const int by = 32;

    // 1. Checkerboard
    int bx1 = gapX;
    for (int py = 0; py < bh / 8; py++) {
      for (int px = 0; px < bw / 8; px++) {
        display.fillRect(bx1 + px * 8, by + py * 8, 8, 8, pColors[(px + py) % 4]);
      }
    }
    display.drawRect(bx1, by, bw, bh, C_BLACK);

    // 2. Horizontal stripes
    int bx2 = bx1 + bw + gapX;
    for (int py = 0; py < bh; py += 16) {
      display.fillRect(bx2, by + py, bw, 16, pColors[(py / 16) % 4]);
    }
    display.drawRect(bx2, by, bw, bh, C_BLACK);

    // 3. Vertical stripes
    int bx3 = bx2 + bw + gapX;
    for (int px = 0; px < bw; px += 16) {
      display.fillRect(bx3 + px, by, 16, bh, pColors[(px / 16) % 4]);
    }
    display.drawRect(bx3, by, bw, bh, C_BLACK);

    // 4. Dot grid
    int bx4 = bx3 + bw + gapX;
    for (int py = 0; py < bh; py += 16) {
      for (int px = 0; px < bw; px += 16) {
        int ci = (px / 16 + py / 16) % 3;
        display.fillCircle(bx4 + px + 8, by + py + 8, 5, pColors[ci]);
      }
    }
    display.drawRect(bx4, by, bw, bh, C_BLACK);

    // Full-width color bar sequence at the bottom
    const int barY = 106;
    const int barH = 12;
    for (int i = 0; i < 4; i++) {
      display.fillRect(14, barY + i * (barH + 2), W - 28, barH, pColors[i]);
      if (pColors[i] == C_WHITE) {
        display.drawRect(14, barY + i * (barH + 2), W - 28, barH, C_BLACK);
      }
    }
  } while (display.nextPage());
}

// =====================================================================
// Screen 6: Dashboard
// =====================================================================
void drawColorCard(int x, int y, int w, int h, const char* title,
                   const char* value, const char* unit, uint16_t accent)
{
  display.drawRoundRect(x, y, w, h, 4, C_BLACK);

  // Header banner inside card (height 16px)
  uint16_t headerBg = accent;
  uint16_t headerText = (accent == C_YELLOW || accent == C_WHITE) ? C_BLACK : C_WHITE;

  display.fillRoundRect(x + 1, y + 1, w - 2, 16, 3, headerBg);
  if (accent == C_WHITE) {
    display.drawFastHLine(x + 1, y + 16, w - 2, C_BLACK);
  }

  // Header title (standard 5x7 font: setCursor Y is the TOP edge)
  display.setTextColor(headerText);
  drawTextInSpan(title, x, w, y + 5, nullptr);

  // Value in FreeSansBold9pt7b (setCursor Y is the BASELINE)
  display.setTextColor(accent == C_WHITE ? C_BLACK : (accent == C_YELLOW ? C_BLACK : accent));
  display.setFont(&FreeSansBold9pt7b);
  int16_t tbx, tby; uint16_t tbw, tbh;
  display.getTextBounds(value, 0, 0, &tbx, &tby, &tbw, &tbh);
  int valX = x + 12 - tbx;
  int valY = y + 40;
  display.setCursor(valX, valY);
  display.print(value);

  // Unit text (standard 5x7 font: setCursor Y is the TOP edge)
  display.setTextColor(C_BLACK);
  display.setFont();
  display.setCursor(valX + tbw + 8, y + 32);
  display.print(unit);
}

void showDashboard()
{
  display.setRotation(DEMO_ROTATION);
  const uint16_t W = display.width();
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(C_WHITE);

    // Header bar
    display.fillRect(0, 0, W, 20, C_BLACK);
    display.setTextColor(C_WHITE);
    drawCenteredText("System Dashboard", 15, &FreeSansBold9pt7b);

    // 2x2 grid of cards
    const int cw = 180, ch = 54;
    const int col1X = 8, col2X = 196;
    const int row1Y = 26, row2Y = 86;

    char uptBuf[16]; snprintf(uptBuf, sizeof(uptBuf), "%lus", millis() / 1000);

    drawColorCard(col1X, row1Y, cw, ch, "TEMPERATURE", "23.5", "degC", C_RED);
    drawColorCard(col2X, row1Y, cw, ch, "HUMIDITY",    "65%",  "RH",   C_BLACK);
    drawColorCard(col1X, row2Y, cw, ch, "BATTERY",     "4.1V", "LiPo", C_YELLOW);
    drawColorCard(col2X, row2Y, cw, ch, "UPTIME",      uptBuf, "running", C_RED);

    // Bottom status and progress bar
    const int barY = 148;
    display.setFont();
    display.setTextColor(C_BLACK);
    display.setCursor(8, barY + 3);
    display.print("Status:");

    const int barX = 64, barW = 264, barH = 14;
    display.drawRect(barX, barY, barW, barH, C_BLACK);
    uint16_t barColors[] = {C_RED, C_YELLOW, C_BLACK, C_RED};
    int segW = (barW - 2) / 4;
    for (int i = 0; i < 4; i++) {
      display.fillRect(barX + 1 + i * segW, barY + 1, segW, barH - 2, barColors[i]);
    }

    display.setTextColor(C_BLACK);
    display.setCursor(barX + barW + 8, barY + 3);
    display.print("100%");
  } while (display.nextPage());
}
