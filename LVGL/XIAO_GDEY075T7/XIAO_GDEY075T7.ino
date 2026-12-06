// XIAO_GDEY075T7.ino
//
// LVGL 9 port of GxEPD2/GDEY075T7/Demo/Demo.ino
//   - Display: 7.5" Black & White ePaper, 800 x 480, UC8179 (GDEY075T7 / Seeed HINK-T075A04)
//   - Host MCU: XIAO MG24, Seeed ePaper Driver Board v2
//   - Panel driver: stock GxEPD2_750_GDEY075T7 (GxEPD2 1.6.9), low-level API only
//     (writeImage / refresh). LVGL has no e-paper driver, so this sketch has its
//     own flush callback.
//
// Same six screens as the GxEPD2 demo, each shown for PAGE_HOLD_MS after its
// refresh finishes: splash, shades & dithering, typography, geometry, patterns,
// dashboard. Then the panel is hibernated.
//
// How it differs from the GxEPD2 demo
//   - Widgets instead of drawing calls. Fonts are Montserrat 14/18/24/32 and
//     unscii-16 (monospace) instead of the Adafruit GFX FreeSans/FreeMono fonts.
//   - LVGL has no dithered fill, so dither/stripe/checker/dot/hatch patterns are
//     tiny 1-bit tile images used as tiled backgrounds (see init_tiles()).
//   - Triangles are drawn from a DRAW_MAIN event with lv_draw_triangle/lv_draw_line.
//
// Display plumbing
//   - One full-frame 1-bit buffer (48,000 bytes + 8 byte palette), DIRECT render mode.
//     LVGL draws at absolute coordinates; each flush hands us the dirty area.
//   - Dirty areas are rounded to multiples of 8 px in x (UC8179 window granularity).
//   - On the last flush of a frame the union of the dirty areas is sent and refreshed
//     once. Every screen change forces a full refresh (clears ghosting).
//
// Uses the sketch-local lv_conf.h (the shared sketchbook one enables TFT_eSPI, which
// does not build on this core). Build with the extra flags below; do NOT override
// build.extra_flags, it carries the core's part-number defines.
//   F="-DLV_CONF_INCLUDE_SIMPLE -I$PWD/LVGL/XIAO_GDEY075T7"
//   arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none \
//     --build-property "compiler.cpp.extra_flags=$F" \
//     --build-property "compiler.c.extra_flags=$F" LVGL/XIAO_GDEY075T7
//
// Build: protocol_stack=none
//
// Pinout (Seeed ePaper Driver Board v2): RST D0, CS D1, BUSY D2, DC D3, SCK D8, MOSI D10

#include <SPI.h>
#include <GxEPD2_BW.h>
#include <lvgl.h>

#define EPD_RST_PIN   D0
#define EPD_CS_PIN    D1
#define EPD_BUSY_PIN  D2
#define EPD_DC_PIN    D3

#define EPD_W 800
#define EPD_H 480
#define ROW_BYTES (EPD_W / 8)
#define PAGE_HOLD_MS 5000

// Types are declared before any function: the Arduino prototype generator
// inserts prototypes ahead of the first function.
struct Tile {
  lv_image_dsc_t dsc;
  uint8_t data[8 + 4 * 30];   // palette + up to 30x30 pixels (4 byte stride)
};
struct Screen { const char *name; void (*build)(); };

GxEPD2_750_GDEY075T7 epd(EPD_CS_PIN, EPD_DC_PIN, EPD_RST_PIN, EPD_BUSY_PIN);

// LVGL I1 buffers start with an 8 byte palette, then 1 bit per pixel, MSB first.
// For black-on-white, bit 1 = white, which matches GxEPD2's bitmap convention.
static uint8_t fb[8 + ROW_BYTES * EPD_H] __attribute__((aligned(4)));

static bool first_frame = true;
static bool force_full = true;
static lv_area_t dirty;
static bool dirty_valid = false;
static volatile bool frame_done = false;
static uint32_t frame_done_ms = 0;

static void rounder_cb(lv_event_t *e) {
  lv_area_t *a = lv_event_get_invalidated_area(e);
  a->x1 &= ~7;          // x start on a byte boundary
  a->x2 |= 7;           // x end on a byte boundary
}

static void flush_cb(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map) {
  const uint8_t *bitmap = px_map + 8;  // skip palette

  if (!dirty_valid) { dirty = *area; dirty_valid = true; }
  else {
    dirty.x1 = min(dirty.x1, area->x1); dirty.y1 = min(dirty.y1, area->y1);
    dirty.x2 = max(dirty.x2, area->x2); dirty.y2 = max(dirty.y2, area->y2);
  }

  if (lv_display_flush_is_last(disp)) {
    bool full = first_frame || force_full;
    uint32_t t0 = millis();
    if (full) {
      epd.writeImageForFullRefresh(bitmap, 0, 0, EPD_W, EPD_H);
      epd.refresh(false);
      epd.writeImageAgain(bitmap, 0, 0, EPD_W, EPD_H);
      first_frame = false;
      force_full = false;
    } else {
      int16_t x = dirty.x1, y = dirty.y1;
      int16_t w = dirty.x2 - dirty.x1 + 1, h = dirty.y2 - dirty.y1 + 1;
      epd.writeImagePart(bitmap, x, y, EPD_W, EPD_H, x, y, w, h);
      epd.refresh(x, y, w, h);
      if (epd.hasFastPartialUpdate) epd.writeImagePartAgain(bitmap, x, y, EPD_W, EPD_H, x, y, w, h);
    }
    dirty_valid = false;
    Serial.print(full ? F("full") : F("partial"));
    Serial.print(F(" refresh ")); Serial.print(millis() - t0); Serial.println(F(" ms"));
    frame_done_ms = millis();
    frame_done = true;
  }
  lv_display_flush_ready(disp);
}

// =====================================================================
// 1-bit pattern tiles (LVGL has no dithered fill)
// =====================================================================
static Tile T_D2, T_D3, T_D4, T_CHECK, T_HSTRIPE, T_VSTRIPE, T_DOTS, T_HATCH;

static void init_tile(Tile &t, int w, int h, bool (*black)(int, int)) {
  int stride = (w + 7) / 8;
  memset(t.data, 0, sizeof(t.data));
  // Palette: index 0 = white, index 1 = black (B, G, R, A)
  memset(t.data, 0xFF, 4);
  t.data[4] = 0; t.data[5] = 0; t.data[6] = 0; t.data[7] = 0xFF;
  for (int y = 0; y < h; y++)
    for (int x = 0; x < w; x++)
      if (black(x, y)) t.data[8 + y * stride + (x >> 3)] |= (0x80 >> (x & 7));
  memset(&t.dsc, 0, sizeof(t.dsc));
  t.dsc.header.magic = LV_IMAGE_HEADER_MAGIC;
  t.dsc.header.cf = LV_COLOR_FORMAT_I1;
  t.dsc.header.w = w;
  t.dsc.header.h = h;
  t.dsc.header.stride = stride;
  t.dsc.data_size = 8 + stride * h;
  t.dsc.data = t.data;
}

static void init_tiles() {
  init_tile(T_D2, 24, 24, [](int x, int y) { return ((x + y) % 2) == 0; });
  init_tile(T_D3, 24, 24, [](int x, int y) { return ((x + y) % 3) == 0; });
  init_tile(T_D4, 24, 24, [](int x, int y) { return ((x + y) % 4) == 0; });
  init_tile(T_CHECK, 30, 30, [](int x, int y) { return (((x / 15) + (y / 15)) % 2) == 0; });
  init_tile(T_HSTRIPE, 8, 24, [](int x, int y) { return (y % 24) < 6; });
  init_tile(T_VSTRIPE, 24, 8, [](int x, int y) { return (x % 24) < 6; });
  init_tile(T_DOTS, 16, 16, [](int x, int y) { return ((x - 11) * (x - 11) + (y - 11) * (y - 11)) <= 16; });
  init_tile(T_HATCH, 8, 8, [](int x, int y) { return ((x - y + 8) % 8) == 0; });
}

// =====================================================================
// Small widget helpers. Everything is a child of the active screen with
// absolute coordinates, like the original drawing calls.
// =====================================================================
enum { F_NONE, F_BLK, F_WHT };
static lv_obj_t *S;   // active screen

static lv_obj_t *box(int x, int y, int w, int h, int r, int fill, int border) {
  lv_obj_t *o = lv_obj_create(S);
  lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_pos(o, x, y);
  lv_obj_set_size(o, w, h);
  lv_obj_set_style_radius(o, r, 0);
  lv_obj_set_style_bg_opa(o, fill == F_NONE ? LV_OPA_TRANSP : LV_OPA_COVER, 0);
  lv_obj_set_style_bg_color(o, fill == F_BLK ? lv_color_black() : lv_color_white(), 0);
  lv_obj_set_style_border_width(o, border, 0);
  lv_obj_set_style_border_color(o, lv_color_black(), 0);
  return o;
}

static lv_obj_t *tiled(int x, int y, int w, int h, int border, const Tile &t) {
  lv_obj_t *o = box(x, y, w, h, 0, F_NONE, border);
  lv_obj_set_style_bg_image_src(o, &t.dsc, 0);
  lv_obj_set_style_bg_image_tiled(o, true, 0);
  return o;
}

static lv_obj_t *circle(int cx, int cy, int r, int fill, int border) {
  return box(cx - r, cy - r, 2 * r + 1, 2 * r + 1, LV_RADIUS_CIRCLE, fill, border);
}

// White text on a black field loses its thin strokes on e-paper (and in the 1-bit
// conversion), so white labels are faux-bolded: the label is drawn three more times
// at +1 px offsets. The 2x scaled unscii font already has 2 px strokes.
static void bold_cb(lv_event_t *e) {
  lv_event_code_t code = lv_event_get_code(e);
  lv_obj_t *o = (lv_obj_t *)lv_event_get_target(e);
  if (code == LV_EVENT_REFR_EXT_DRAW_SIZE) { lv_event_set_ext_draw_size(e, 2); return; }
  if (code != LV_EVENT_DRAW_MAIN) return;
  lv_layer_t *layer = lv_event_get_layer(e);
  lv_draw_label_dsc_t d;
  lv_draw_label_dsc_init(&d);
  lv_obj_init_draw_label_dsc(o, LV_PART_MAIN, &d);
  d.text = lv_label_get_text(o);
  lv_area_t a;
  lv_obj_get_coords(o, &a);
  static const int8_t off[3][2] = {{1, 0}, {0, 1}, {1, 1}};
  for (int i = 0; i < 3; i++) {
    lv_area_t b = a;
    lv_area_move(&b, off[i][0], off[i][1]);
    lv_draw_label(layer, &d, &b);
  }
}

static lv_obj_t *lbl(const char *t, const lv_font_t *f, bool white) {
  lv_obj_t *l = lv_label_create(S);
  lv_label_set_text(l, t);
  lv_obj_set_style_text_font(l, f, 0);
  lv_obj_set_style_text_color(l, white ? lv_color_white() : lv_color_black(), 0);
  if (white && f != &lv_font_unscii_16) lv_obj_add_event_cb(l, bold_cb, LV_EVENT_ALL, NULL);
  return l;
}

static lv_obj_t *lbl_at(const char *t, const lv_font_t *f, bool white, int x, int y) {
  lv_obj_t *l = lbl(t, f, white);
  lv_obj_set_pos(l, x, y);
  return l;
}

static lv_obj_t *lbl_top_mid(const char *t, const lv_font_t *f, bool white, int y) {
  lv_obj_t *l = lbl(t, f, white);
  lv_obj_align(l, LV_ALIGN_TOP_MID, 0, y);
  return l;
}

static lv_obj_t *lbl_in(const char *t, const lv_font_t *f, bool white, lv_obj_t *base, int dx = 0, int dy = 0) {
  lv_obj_t *l = lbl(t, f, white);
  lv_obj_align_to(l, base, LV_ALIGN_CENTER, dx, dy);
  return l;
}

static void header(const char *title) {
  box(0, 0, EPD_W, 40, 0, F_BLK, 0);
  lbl_top_mid(title, &lv_font_montserrat_18, true, 10);
}

static void footer(const char *text) {
  lbl_top_mid(text, &lv_font_montserrat_14, false, EPD_H - 30);
}

static void triangle_cb(lv_event_t *e) {
  lv_obj_t *o = (lv_obj_t *)lv_event_get_target(e);
  lv_layer_t *layer = lv_event_get_layer(e);
  bool filled = (bool)(uintptr_t)lv_event_get_user_data(e);
  lv_area_t a;
  lv_obj_get_coords(o, &a);
  int x = a.x1, y = a.y1;

  if (filled) {
    lv_draw_triangle_dsc_t d;
    lv_draw_triangle_dsc_init(&d);
    d.color = lv_color_black();
    d.opa = LV_OPA_COVER;
    d.p[0].x = x;      d.p[0].y = y + 60;
    d.p[1].x = x + 30; d.p[1].y = y;
    d.p[2].x = x + 60; d.p[2].y = y + 60;
    lv_draw_triangle(layer, &d);
  } else {
    const int pts[2][3][2] = {
      {{0, 60}, {30, 0}, {60, 60}},
      {{3, 56}, {30, 6}, {57, 56}},
    };
    for (int t = 0; t < 2; t++) {
      for (int i = 0; i < 3; i++) {
        lv_draw_line_dsc_t l;
        lv_draw_line_dsc_init(&l);
        l.color = lv_color_black();
        l.width = 1;
        l.opa = LV_OPA_COVER;
        l.p1.x = x + pts[t][i][0];           l.p1.y = y + pts[t][i][1];
        l.p2.x = x + pts[t][(i + 1) % 3][0]; l.p2.y = y + pts[t][(i + 1) % 3][1];
        lv_draw_line(layer, &l);
      }
    }
  }
}

static void triangle(int x, int y, bool filled) {
  lv_obj_t *o = box(x, y, 61, 61, 0, F_NONE, 0);
  lv_obj_add_event_cb(o, triangle_cb, LV_EVENT_DRAW_MAIN, (void *)(uintptr_t)filled);
}

// =====================================================================
// Screen 1: Splash
// =====================================================================
static void show_splash() {
  const int W = EPD_W, H = EPD_H;
  tiled(10, 10, W - 20, 12, 0, T_D2);
  box(10, 30, W - 20, H - 40, 0, F_NONE, 1);
  box(12, 32, W - 24, H - 44, 0, F_NONE, 1);

  lv_obj_t *banner = box(0, 0, 10, 10, 0, F_BLK, 0);
  lv_obj_set_size(banner, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
  lv_obj_set_style_pad_hor(banner, 20, 0);
  lv_obj_set_style_pad_ver(banner, 11, 0);
  lv_obj_align(banner, LV_ALIGN_TOP_MID, 0, H / 2 - 114);
  lv_obj_t *t = lv_label_create(banner);
  lv_label_set_text(t, "XIAO MG24 + ePaper");
  lv_obj_set_style_text_font(t, &lv_font_montserrat_32, 0);
  lv_obj_set_style_text_color(t, lv_color_white(), 0);

  lbl_top_mid("7.5\" Monochrome e-Paper Display", &lv_font_montserrat_24, false, H / 2 - 36);
  box(W / 4, H / 2 + 15, W / 2, 1, 0, F_BLK, 0);
  box(W / 4, H / 2 + 18, W / 2, 1, 0, F_BLK, 0);
  lbl_top_mid("LVGL 9 + GDEY075T7 Demo", &lv_font_montserrat_18, false, H / 2 + 32);
  lbl_top_mid("800 x 480 | Black & White", &lv_font_montserrat_14, false, H / 2 + 70);

  tiled(10, H - 22, W - 20, 12, 0, T_D2);
  lbl_top_mid("Seeed Studio ePaper Driver Board v2", &lv_font_montserrat_14, false, H - 55);
}

// =====================================================================
// Screen 2: Shades & Dithering
// =====================================================================
static void show_shades() {
  const int W = EPD_W, H = EPD_H;
  header("Monochrome Shades & Dithering");

  const char *names[] = {"Solid Black", "50% Dither", "33% Dither", "25% Dither", "Solid White"};
  const Tile *tiles[] = {nullptr, &T_D2, &T_D3, &T_D4, nullptr};
  int sw = 130, sh = 140, gap = 18;
  int sx = (W - 5 * sw - 4 * gap) / 2;
  int sy = 70;

  for (int i = 0; i < 5; i++) {
    int x = sx + i * (sw + gap);
    if (i == 0) {
      box(x, sy, sw, sh, 6, F_BLK, 2);
    } else {
      box(x, sy, sw, sh, 6, F_NONE, 2);
      if (tiles[i]) tiled(x + 2, sy + 2, sw - 4, sh - 4, 0, *tiles[i]);
    }
    lv_obj_t *n = lbl(names[i], &lv_font_montserrat_14, false);
    lv_obj_align(n, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_set_pos(n, x + (sw - lv_obj_get_width(n)) / 2, sy + sh + 10);
  }

  int row2Y = sy + sh + 50;
  lbl_at("Shading & Contrast Combinations:", &lv_font_montserrat_14, false, sx, row2Y - 14);

  int cx = sx;
  lv_obj_t *c1 = box(cx, row2Y + 15, 220, 80, 8, F_BLK, 0);
  lbl_in("Solid Inverted", &lv_font_montserrat_18, true, c1);

  cx += 250;
  box(cx, row2Y + 15, 220, 80, 8, F_NONE, 1);
  tiled(cx + 2, row2Y + 17, 216, 76, 0, T_D2);
  lv_obj_t *c2 = box(cx + 8, row2Y + 30, 204, 50, 4, F_WHT, 1);
  lbl_in("Dithered Frame", &lv_font_montserrat_18, false, c2);

  cx += 250;
  lv_obj_t *c3 = box(cx, row2Y + 15, 220, 80, 8, F_NONE, 1);
  box(cx + 4, row2Y + 19, 212, 72, 6, F_NONE, 1);
  box(cx + 8, row2Y + 23, 204, 64, 4, F_NONE, 1);
  lbl_in("Nested Border", &lv_font_montserrat_18, false, c3);

  footer("Monochrome GDEY075T7 High-Contrast UI");
}

// =====================================================================
// Screen 3: Typography
// =====================================================================
static void show_typography() {
  const int W = EPD_W;
  header("Monochrome Typography");

  int y = 82, x = 40;
  lbl_at("Montserrat 32 px", &lv_font_montserrat_32, false, x, y - 32);
  y += 50;
  lbl_at("Montserrat 24 px - Sharp & Crisp", &lv_font_montserrat_24, false, x, y - 24);
  y += 45;
  lbl_at("Montserrat 18 px - High Contrast Reading", &lv_font_montserrat_18, false, x, y - 18);
  y += 40;
  lbl_at("Montserrat 14 px - Ideal for body text and metadata paragraphs on 800x480 resolution.",
         &lv_font_montserrat_14, false, x, y - 14);
  y += 35;
  box(x, y, W - 80, 1, 0, F_BLK, 0);
  box(x, y + 2, W - 80, 1, 0, F_BLK, 0);
  y += 25;

  int bx = x, bw = 240, bh = 36, bgap = 8;
  const char *labels[] = {"White on Black", "Black on White", "Dithered Badge", "Double Outlined"};
  for (int i = 0; i < 4; i++) {
    int by2 = y + i * (bh + bgap);
    lv_obj_t *b;
    bool white = false;
    if (i == 0) {
      b = box(bx, by2, bw, bh, 6, F_BLK, 0);
      white = true;
    } else if (i == 1) {
      b = box(bx, by2, bw, bh, 6, F_NONE, 2);
    } else if (i == 2) {
      b = box(bx, by2, bw, bh, 6, F_NONE, 1);
      tiled(bx + 2, by2 + 2, bw - 4, bh - 4, 0, T_D2);
      b = box(bx + 15, by2 + 6, bw - 30, bh - 12, 4, F_WHT, 1);
    } else {
      b = box(bx, by2, bw, bh, 6, F_NONE, 1);
      box(bx + 4, by2 + 4, bw - 8, bh - 8, 4, F_NONE, 1);
    }
    lbl_in(labels[i], &lv_font_montserrat_18, white, b);
  }

  int rbx = bx + bw + 40;
  box(rbx, y, W - rbx - 40, 4 * bh + 3 * bgap, 6, F_BLK, 0);
  lbl_at("Monospace Code Block", &lv_font_unscii_16, true, rbx + 15, y + 8);
  const char *codeLines[] = {
    "#include <lvgl.h>",
    "lv_display_t *d =",
    "  lv_display_create(",
    "    800, 480);",
    "lv_display_set_color_",
    "  format(d,",
    "  LV_COLOR_FORMAT_I1);",
  };
  int ry = y + 32;
  for (int i = 0; i < 7; i++) {
    lbl_at(codeLines[i], &lv_font_unscii_16, true, rbx + 15, ry);
    ry += 18;
  }

  footer("Clean typography on 7.5 inch e-Paper");
}

// =====================================================================
// Screen 4: Geometry
// =====================================================================
static void show_geometry() {
  header("Monochrome GFX Geometry");

  for (int i = 0; i < 5; i++) {
    int x = 40 + i * 55, y = 60 + i * 14;
    if (i % 2 == 0) {
      box(x, y, 110, 65, 0, F_BLK, 0);
    } else {
      box(x, y, 110, 65, 0, F_NONE, 1);
      tiled(x + 2, y + 2, 106, 61, 0, T_D2);
    }
  }

  for (int i = 0; i < 5; i++) {
    int cx = 500 + i * 60;
    if (i % 2 == 0) {
      circle(cx, 100, 25, F_BLK, 0);
    } else {
      circle(cx, 100, 25, F_NONE, 1);
      circle(cx, 100, 20, F_NONE, 1);
    }
  }

  int ty = 210;
  for (int i = 0; i < 5; i++) triangle(60 + i * 130, ty, i % 2 == 0);

  int ox = 200, oy = 370;
  for (int r = 0; r < 5; r++) circle(ox, oy, 60 - r * 11, F_NONE, 2);

  int wx = 540, wy = 310;
  box(wx, wy, 55, 55, 0, F_BLK, 0);
  box(wx + 55, wy, 55, 55, 0, F_NONE, 1);
  tiled(wx + 57, wy + 2, 51, 51, 0, T_D2);
  box(wx + 110, wy, 55, 55, 0, F_NONE, 1);
  tiled(wx + 112, wy + 2, 51, 51, 0, T_D3);
  box(wx, wy + 55, 55, 55, 0, F_NONE, 1);
  box(wx + 2, wy + 57, 51, 51, 0, F_NONE, 1);
  box(wx + 55, wy + 55, 55, 55, 0, F_BLK, 0);
  circle(wx + 82, wy + 82, 18, F_WHT, 0);
  box(wx + 110, wy + 55, 55, 55, 0, F_NONE, 1);
  circle(wx + 137, wy + 82, 18, F_BLK, 0);

  footer("High-resolution 800x480 LVGL Primitives");
}

// =====================================================================
// Screen 5: Patterns & Textures
// =====================================================================
static void show_patterns() {
  const int W = EPD_W;
  header("Monochrome Graphic Patterns");

  int bx = 30, by = 55, bw = 150, bh = 150, gap = 25;
  const char *names[] = {"Checkerboard", "H-Stripes", "V-Stripes", "Dot Matrix"};
  const Tile *tiles[] = {&T_CHECK, &T_HSTRIPE, &T_VSTRIPE, &T_DOTS};
  for (int i = 0; i < 4; i++) {
    int x = bx + i * (bw + gap);
    lbl_at(names[i], &lv_font_montserrat_14, false, x + 10, by + 2);
    tiled(x, by + 20, bw, bh, 1, *tiles[i]);
  }

  int barY = by + 20 + bh + 25;
  lbl_at("Contrast gradient bars:", &lv_font_montserrat_14, false, bx, barY - 19);
  int barH = 18, bar_w = W - 2 * bx;
  box(bx, barY + 10, bar_w, barH, 0, F_BLK, 0);
  tiled(bx, barY + 10 + (barH + 4), bar_w, barH, 1, T_D2);
  tiled(bx, barY + 10 + 2 * (barH + 4), bar_w, barH, 1, T_D3);
  tiled(bx, barY + 10 + 3 * (barH + 4), bar_w, barH, 1, T_HATCH);

  footer("Precision dithering & hatch patterns");
}

// =====================================================================
// Screen 6: Dashboard
// =====================================================================
static void card(int x, int y, int w, int h, const char *title, const char *value,
                 const char *unit, bool inverted) {
  lv_obj_t *c, *strip;
  if (inverted) {
    c = box(x, y, w, h, 6, F_BLK, 0);
    strip = box(x + 2, y + 2, w - 4, 26, 4, F_WHT, 0);
  } else {
    c = box(x, y, w, h, 6, F_NONE, 2);
    strip = box(x + 2, y + 2, w - 4, 26, 4, F_BLK, 0);
  }
  lbl_in(title, &lv_font_montserrat_18, !inverted, strip);
  lv_obj_t *v = lbl(value, &lv_font_montserrat_32, inverted);
  lv_obj_align_to(v, c, LV_ALIGN_CENTER, 0, -4);
  lv_obj_t *u = lbl(unit, &lv_font_montserrat_24, inverted);
  lv_obj_align_to(u, c, LV_ALIGN_BOTTOM_MID, 0, -6);
}

static void show_dashboard() {
  const int W = EPD_W;
  header("XIAO MG24 System Dashboard");

  int cw = 170, ch = 130, gap = 20;
  int sx = (W - 4 * cw - 3 * gap) / 2;
  int row1Y = 60;

  static char uptBuf[16];
  snprintf(uptBuf, sizeof(uptBuf), "%lu", (unsigned long)(millis() / 1000));

  card(sx,                  row1Y, cw, ch, "Temp",     "24.2",  "Celsius", false);
  card(sx + cw + gap,       row1Y, cw, ch, "Humidity", "58",    "% RH",    true);
  card(sx + 2 * (cw + gap), row1Y, cw, ch, "Heap",     "OK",    "status",  false);
  card(sx + 3 * (cw + gap), row1Y, cw, ch, "Uptime",   uptBuf,  "seconds", true);

  int logY = row1Y + ch + 20;
  box(sx, logY, W - 2 * sx, 200, 6, F_NONE, 2);
  lv_obj_t *strip = box(sx + 2, logY + 2, W - 2 * sx - 4, 26, 4, F_BLK, 0);
  lbl_at("System Status & Diagnostics", &lv_font_montserrat_18, true, sx + 15, logY + 4);
  (void)strip;

  const char *logs[] = {
    "Host MCU: Seeed Studio XIAO MG24",
    "Driver Board: Seeed ePaper Expansion Board v2",
    "Panel: GxEPD2_750_GDEY075T7 (7.5\" BW 800x480)",
    "UI: LVGL 9, I1 direct mode, 48 KB frame buffer",
    "Status: All 6 demo screens rendered successfully",
  };
  int ly = logY + 36;
  for (int i = 0; i < 5; i++) {
    circle(sx + 20, ly + 8, 5, i % 2 == 0 ? F_BLK : F_NONE, 1);
    lbl_at(logs[i], &lv_font_montserrat_14, false, sx + 36, ly);
    ly += 28;
  }

  int barY = logY + 210;
  lbl_at("Progress:", &lv_font_montserrat_18, false, sx, barY - 3);
  int barX = sx + 170, barW = W - 2 * sx - 210, barH = 20;
  lv_obj_t *bar = lv_bar_create(S);
  lv_obj_set_pos(bar, barX, barY);
  lv_obj_set_size(bar, barW, barH);
  lv_obj_set_style_radius(bar, 0, LV_PART_MAIN);
  lv_obj_set_style_radius(bar, 0, LV_PART_INDICATOR);
  lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_set_style_bg_color(bar, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_style_border_width(bar, 2, LV_PART_MAIN);
  lv_obj_set_style_border_color(bar, lv_color_black(), LV_PART_MAIN);
  lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_INDICATOR);
  lv_obj_set_style_bg_color(bar, lv_color_black(), LV_PART_INDICATOR);
  lv_bar_set_value(bar, 100, LV_ANIM_OFF);
  lbl_at("100%", &lv_font_montserrat_14, false, barX + barW + 8, barY + 2);

  footer("Ultra-low power monochrome e-Paper display");
}

// =====================================================================
// Screen sequencing
// =====================================================================
static const Screen screens[] = {
  {"Splash", show_splash},
  {"Grayscale & Dithering", show_shades},
  {"Typography", show_typography},
  {"Geometry", show_geometry},
  {"Patterns", show_patterns},
  {"Dashboard", show_dashboard},
};
static const int N_SCREENS = sizeof(screens) / sizeof(screens[0]);
static int current = -1;
static bool finished = false;

static void show_screen(int i) {
  Serial.print(F("[XIAO MG24] Screen ")); Serial.print(i + 1);
  Serial.print(F(": ")); Serial.println(screens[i].name);
  lv_obj_clean(S);
  lv_obj_set_style_bg_color(S, lv_color_white(), 0);
  lv_obj_set_style_bg_opa(S, LV_OPA_COVER, 0);
  force_full = true;      // full refresh on every screen change
  frame_done = false;
  screens[i].build();
  current = i;
}

void setup() {
  Serial.begin(115200);
  uint32_t t = millis();
  while (!Serial && millis() - t < 2000) {}   // bounded: Serial is EUSART0, not USB CDC
  Serial.println(F("[XIAO MG24] LVGL Demo - 7.5\" BW (GDEY075T7)"));

  epd.init(115200, true, 2, false);

  lv_init();
  lv_tick_set_cb([]() -> uint32_t { return millis(); });

  lv_display_t *disp = lv_display_create(EPD_W, EPD_H);
  lv_display_set_color_format(disp, LV_COLOR_FORMAT_I1);
  lv_display_set_buffers(disp, fb, NULL, sizeof(fb), LV_DISPLAY_RENDER_MODE_DIRECT);
  lv_display_set_flush_cb(disp, flush_cb);
  lv_display_add_event_cb(disp, rounder_cb, LV_EVENT_INVALIDATE_AREA, NULL);

  S = lv_screen_active();
  init_tiles();
  show_screen(0);
}

void loop() {
  if (finished) { delay(1000); return; }
  lv_timer_handler();

  if (frame_done && millis() - frame_done_ms >= PAGE_HOLD_MS) {
    if (current + 1 < N_SCREENS) {
      show_screen(current + 1);
    } else {
      Serial.println(F("[XIAO MG24] Demo complete. Hibernating."));
      epd.hibernate();
      finished = true;
    }
  }
  delay(10);
}
