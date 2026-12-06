# Seeed Studio XIAO MG24 Sketches and E-Paper Drivers

[![GitHub](https://img.shields.io/badge/GitHub-xiao--mg24--arduino--examples-blue?logo=github)](https://github.com/melastmohican/xiao-mg24-arduino-examples)

Arduino sketches and display drivers for the Seeed Studio XIAO MG24 (Sense), powered by the Silicon Labs EFR32MG24 microcontroller (ARM Cortex-M33, 2.4 GHz multi-protocol radio for BLE 5.4, Matter, and Thread).

This repository contains standalone test sketches, protocol examples, and e-paper display drivers targeting the Seeed Studio ePaper Driver Board for XIAO v2 (24-pin FPC) and Good Display DESPI-C102 (30-pin FPC) across multiple display controllers (SSD1680, SSD1683, SSD1685, SSD1677, UC8253, JD79660, JD79661, JD79667, IST7163, UC8151D, SSD2681, JD79676A, UC8175, UC8179).

## Hardware Setup

- Board: Seeed Studio XIAO MG24 or XIAO MG24 Sense
- Microcontroller: Silicon Labs EFR32MG24
- Display Shields:
  - Seeed Studio ePaper Driver Board for XIAO v2 (standard 24-pin FPC panels)
  - Good Display DESPI-C102 (30-pin FPC for 1.02" flexible panel, direct 3.3V connection)

### Pinout

![Seeed Studio XIAO MG24 Pinout](https://files.seeedstudio.com/wiki/XIAO_MG24/Getting_Start/XIAO_MG24_front_pinout.png)

- Default Shield Wiring:
  - `EPD_RST_PIN`: `D0`
  - `EPD_CS_PIN`: `D1`
  - `EPD_BUSY_PIN`: `D2`
  - `EPD_DC_PIN`: `D3`
  - `EPD_SCK_PIN`: `D8`
  - `EPD_MOSI_PIN`: `D10`

Hardware SPI uses fixed variant pins (D8 for SCK, D10 for MOSI). Serial communication runs over EUSART0 bridged via CMSIS-DAP at 115200 baud.

## Software Prerequisites

- Tool: `arduino-cli` 1.5.1 or later
- Core: `SiliconLabs:silabs` version 4.0.0
- Board FQBN: `SiliconLabs:silabs:xiao_mg24`
- Required Libraries (placed in the Arduino sketchbook `libraries` folder):
  - GxEPD2 (version 1.6.9)
  - Adafruit_GFX
  - Adafruit_EPD
  - Seeed_GFX2 (only for `Seeed_GFX2/`; clone <https://github.com/Seeed-Studio/Seeed_GFX2>)

### Protocol Stack Selection

The Silicon Labs Arduino core compiles the radio stack directly into the binary. You must supply the correct `protocol_stack` option during compilation:

- `protocol_stack=none`: Used for Blink, hwinfo, all GxEPD2 demos, all Adafruit_EPD sketches, and vendor drivers.
- `protocol_stack=ble_silabs`: Required for `ble_scan`.
- `protocol_stack=matter`: Required for `matter_lightbulb` and `matter_decommission`.

## Directory Structure and Sketches

### 1. Silicon Labs Core Examples

- `Blink/`: Onboard LED toggle test using core active-low definitions (`LED_BUILTIN_ACTIVE`, `LED_BUILTIN_INACTIVE`).
- `hwinfo/`: Diagnostics reporting board type, radio stack type, internal CPU temperature (`getCPUTemp()`), and heap high watermark (`getHeapHighWatermark()`).
- `ble_scan/`: Event-driven BLE 5.4 scanner processing scan responses via the `sl_bt_on_event()` callback.
- `matter_lightbulb/`: Matter-over-Thread lightbulb accessory demo.
- `matter_decommission/`: Utility sketch that clears non-volatile Matter fabric credentials when re-pairing fails.
- `epd_diag_jd7966x_rev/`: Diagnostic that reads the `R70H` revision register of JD79661/JD79667/JD79676 e-paper controllers over a bit-banged 3-wire bus, to tell panels apart when a picture cannot (e.g. GDEY029F52 reads `83 02 01`, GDEY029F51H reads `85 02 01`). Never powers on or refreshes the panel.

### 2. GxEPD2 Display Demos (`GxEPD2/`)

Standardized 6-page demonstration suites (splash, palette, typography, geometry, patterns, dashboard) using paged memory rendering:

- `GxEPD2/GDEM0213B74/Demo/`: 2.13 inch Black and White (122x250, SSD1680)
- `GxEPD2/GDEY0266T90/Demo/`: 2.66 inch Black and White (152x296, SSD1680)
- `GxEPD2/GDEY037T03/Demo/`: 3.7 inch Black and White (280x480)
- `GxEPD2/GDEQ0426T82/Demo/`: 4.26 inch Black and White (800x480, segmented buffer capped at 64 KB)
- `GxEPD2/GDEQ0426T82/MacPaint/`: Port of upiir's Seeed ePaper partial update handwriting demo. Renders a centered 640x480 MacPaint canvas on the 800x480 panel, followed by real-time cursive handwriting partial updates.
- `GxEPD2/GDEH0154Z90/Demo/`: 1.54 inch 3-color Red/Black/White (200x200)
- `GxEPD2/GDEY0266Z90/Demo/`: 2.66 inch 3-color Red/Black/White (152x296)
- `GxEPD2/GDEY0213F51/Demo/`: 2.13 inch 4-color Red/Yellow/Black/White (122x250)
- `GxEPD2/GDEM0154F51H/Demo/`: 1.54 inch 4-color Red/Yellow/Black/White (200x200, JD79660)
- `GxEPD2/GDEM037F51/Demo/`: 3.7 inch 4-color Red/Yellow/Black/White (240x416, IST7163). Dashboard text is right-aligned and shortened to fit the 240 px width.
- `GxEPD2/GDEW0215T12/Demo/`: 2.15 inch Black and White (208x112, UC8151D) with custom in-sketch panel driver class for GDEW0215T12 (formerly GDEW0215T11).
- `GxEPD2/GDEM0154F61H/Demo/`: 1.54 inch 4-color Red/Yellow/Black/White (200x200, SSD2681) with custom in-sketch panel driver class.
- `GxEPD2/GDEY0213F52/Demo/`: 2.13 inch 4-color Red/Yellow/Black/White (250x122, JD79676A) with custom in-sketch panel driver class.
- `GxEPD2/GDEY0266T90H/Demo/`: 2.66 inch Black and White (360x184, SSD1685) with custom in-sketch panel driver class (derived from the library's SSD1685 `GDEY029T71H`).
- `GxEPD2/GDEW0102I4FC/Demo/`: 1.02 inch Black and White (80x128, UC8175). Standard 5-page demo suite.
- `GxEPD2/GDEY042T81/Demo/`: 4.2 inch Black and White (400x300, SSD1683). Standard 6-page demo suite using stock `GxEPD2_420_GDEY042T81`, laid out for native landscape (`DEMO_ROTATION 0`; GxEPD2 rotation 1 would be 300x400 portrait).
- `GxEPD2/GDEY029F52/Demo/`: 2.9 inch 4-color Red/Yellow/Black/White (296x128, JD79661) with custom in-sketch panel driver class (no stock GxEPD2 class exists). Standard 6-page demo suite.
- `GxEPD2/GDEY029F51H/Demo/`: 2.9 inch 4-color Red/Yellow/Black/White (168x384 native, 384x168 landscape, JD79667) using stock `GxEPD2_290c_GDEY029F51H`. Standard 6-page demo suite.
- `GxEPD2/GDEY0213B74/Demo/`: 2.13 inch Black and White (250x122, SSD1680Z8). Standard 6-page demo suite using stock `GxEPD2_213_GDEY0213B74` (the existing `GxEPD2/GDEM0213B74/Demo/` uses the separate GDEM class).

- `GxEPD2/GDEY075T7/Demo/`: 7.5 inch Black and White (800x480, UC8179). Standard 6-page demo suite using stock `GxEPD2_750_GDEY075T7`.

### 3. Adafruit_EPD Driver Implementations (`Adafruit_EPD/`)

- `Adafruit_EPD/XIAO_Waveshare_3in52/`: Waveshare 3.52 inch tricolor (240x360, UC8253) with an in-sketch panel class and custom timing initialization.
- `Adafruit_EPD/XIAO_Waveshare_2in66b/`: Waveshare 2.66 inch tricolor (152x296, SSD1680) using `ThinkInk_266_Tricolor_MFGNR`.
- `Adafruit_EPD/XIAO_Waveshare_2in66/`: Waveshare 2.66 inch monochrome (152x296, SSD1680) supporting 1-bit monochrome and 4-level grayscale via `ThinkInk_266_Grayscale4_MFGN`.
- `Adafruit_EPD/XIAO_Waveshare_1in54g/`: Waveshare 1.54 inch 4-color (200x200, JD79660) subclassing `Adafruit_JD79661`.
- `Adafruit_EPD/XIAO_GDEW0215T12/`: Good Display 2.15 inch monochrome (208x112, UC8151D) with in-sketch panel class and partial refresh, for GDEW0215T12 (formerly GDEW0215T11).
- `Adafruit_EPD/XIAO_GDEM0154F61H/`: Good Display 1.54 inch 4-color (200x200, SSD2681) subclassing `Adafruit_JD79661`.
- `Adafruit_EPD/XIAO_GDEY0213F52/`: Good Display 2.13 inch 4-color (250x122, JD79676A) subclassing `Adafruit_JD79661` with the short Good Display init.
- `Adafruit_EPD/XIAO_GDEY0266T90H/`: Good Display 2.66 inch Black and White (360x184, SSD1685) subclassing `Adafruit_SSD1680` with a mono init table.
- `Adafruit_EPD/XIAO_GDEW0102I4FC/`: Good Display 1.02 inch Black and White (80x128, UC8175) subclassing `Adafruit_UC8151D` with (128, 80) long-axis-first layout and hardware BUSY check.
- `Adafruit_EPD/XIAO_GDEY042T81/`: Good Display GDEY042T81 / Waveshare 4.2 inch monochrome and 4-level grayscale (400x300, SSD1683) using stock `ThinkInk_420_Grayscale4_MFGN` in 4-level grayscale mode.
- `Adafruit_EPD/XIAO_GDEY029F52/`: Good Display 2.9 inch 4-color (296x128, JD79661) subclassing `Adafruit_JD79661` with the vendor's init table (no stock 2.9" quad-color ThinkInk class exists).
- `Adafruit_EPD/XIAO_GDEY029F51H/`: Good Display 2.9 inch 4-color (168x384 native, 384x168 landscape, JD79667) subclassing `Adafruit_JD79667` with Good Display's TRES 168x384 init table.
- `Adafruit_EPD/XIAO_GDEM0213B74/`: Good Display GDEM0213B74 2.13 inch Black and White (250x122, SSD1680Z8) using stock `ThinkInk_213_Mono_B74` (RAM column offset 1). Full refresh only; a border on each screen shows any column shift.
- `Adafruit_EPD/XIAO_GDEY0213B74/`: Good Display GDEY0213B74 2.13 inch Black and White (250x122, SSD1680Z8) using stock `ThinkInk_213_Mono_GDEY0213B74` (RAM column offset 0).
- `Adafruit_EPD/XIAO_GDEQ0426T82_MacPaint/`: Evaluation sketch running the identical MacPaint handwriting animation using `ThinkInk_426_Grayscale4_GDEQ`. Clean solid strokes, but runs at ~1.5s per dot because `Adafruit_SSD1677` lacks windowed SPI transmission and retransmits the full 48 KB buffer twice over SPI per point.

- `Adafruit_EPD/XIAO_GDEY075T7/`: Good Display GDEY075T7 7.5 inch Black and White (800x480, UC8179) using stock `ThinkInk_750_Mono_AAAMFGN`.

### 4. Waveshare Vendored Drivers (`Waveshare_*/`)

Self-contained C drivers adapted from Waveshare reference implementations:

- `Waveshare_3in52/`: Bare 3.52 inch tricolor driver (UC8253) using DEV_Config and GUI_Paint.
- `Waveshare_2in66br/`: 2.66 inch tricolor driver (SSD1680) with 180-degree byte-level raster inversion.
- `Waveshare_2in66/`: 2.66 inch monochrome driver (SSD1680) with 40-second busy timeout guard and 180-degree orientation correction.
- `Waveshare_1in54g/`: 1.54 inch 4-color driver (JD79660) with 2-bit-per-pixel buffer handling (10,000 bytes total).
- `Waveshare_3in7g/`: 3.7 inch 4-color driver (IST7163) with 2-bit-per-pixel buffer handling (24,960 bytes total).
- `Waveshare_2in9g/`: 2.9 inch 4-color driver (JD79661, 296x128) with 40-second busy timeout guard and 2-bit-per-pixel buffer handling (9,472 bytes total). Waveshare's current 2.9" (G), same glass as Good Display GDEY029F52.
- `Waveshare_2in13_V4/`: 2.13 inch black/white driver (SSD1680Z8, 250x122) from Waveshare's `epd2in13_V4` Arduino demo, with 40-second busy timeout guard and a once-only SPI start. Runs on both the GDEM0213B74 and the GDEY0213B74.
- `Waveshare_4in2/`: 4.2 inch monochrome driver (SSD1683) based on Waveshare `epd4in2_V2`, with 40-second busy timeout guard, 2-gray bitmap, partial refresh with `Paint`, and 4-gray display modes.

- `Waveshare_7in5_V2/`: 7.5 inch black/white driver (UC8179, 800x480) from Waveshare's current `Arduino_R4` `epd7in5_V2` demo, using the panel's factory waveform, with a 40-second busy timeout guard.

### 5. Good Display Official Samples (`good_display/`)

Low-level vendor examples demonstrating specific controller waveform modes:

- `good_display/GDEQ0426T82_MacPaint/`: Custom bare-metal register driver for the 4.26 inch panel (SSD1677). Best overall performer: ~0.45s per point, zero ghosting, full 48 KB MCU canvas buffering with 18-byte partial window register streaming, and dual RAM (`0x24`/`0x26`) synchronization.
- `good_display/GDEY0266Z90/`: 2.66 inch tricolor sample with fast and partial refresh routines.
- `good_display/GDEY0266T90/`: 2.66 inch monochrome sample with standard full refresh (2s), fast refresh (1.0s to 1.5s), and partial refresh clock demo (0.5s).
- `good_display/GDEM0154F51H/`: 1.54 inch 4-color sample testing full refresh (20s) and fast update mode (12s to 15s).
- `good_display/GDEM037F51/`: 3.7 inch 4-color sample testing full refresh (20s) and fast update mode (12s to 15s).
- `good_display/GDEY037T03_4G/`: 3.7 inch monochrome (240x416, UC8253) 4-gray check using Good Display's `GDEY037T03-FP4G` sample. Clears, shows a monochrome image, then the 4-gray image, so you can tell whether a given glass renders real gray.
  - **Source:** Good Display's ESP32 sample for GDEY037T03, `A32-GDEY037T03.rar` from <https://www.good-display.com/product/437.html> (direct link: <https://v4.cecdn.yun300.cn/100001_1909185148/A32-GDEY037T03.rar>). The archive's inner folder is `A32-GDEY037T03-FP4G-20240815`. "FP4G" is a folder tag, not a part number. `Display_EPD_W21.cpp`, `Display_EPD_W21.h` and `Ap_29demo.h` are Good Display's, unmodified. `Display_EPD_W21_spi.*` and the `.ino` are adapted for the XIAO MG24 pins.
  - **Result on the Adafruit 6395 (ZJY240416-037BAAMFGN, 15 Oct 2026):** the 4-gray image renders as plain black and white. Good Display's own GDEY037T03 spec (25.01.08) and the ZJY spec both list "2 Grey Level". The demo's `EPD_Init_4G` only selects a gray waveform if the glass's OTP contains one.
- `good_display/GDEW0215T12/`: 2.15 inch monochrome sample testing full refresh (3s) and partial refresh clock (0.5s), for GDEW0215T12 (formerly GDEW0215T11).
- `good_display/GDEM0154F61H/`: 1.54 inch 4-color sample (SSD2681) testing full refresh (20s) and fast update mode (12s to 15s).
- `good_display/GDEY0213F52/`: 2.13 inch 4-color sample (JD79676A) testing full refresh (11s) and fast update mode.
- `good_display/GDEY0266T90H/`: 2.66 inch B/W 360x184 sample (SSD1685) testing full refresh (2s), fast refresh 1 (1.5s) and 2 (1.0s), and a partial refresh clock.
- `good_display/GDEW0102I4FC/`: 1.02 inch monochrome sample (80x128, UC8175) testing full refresh and deep sleep.
- `good_display/GDEY042T81/`: 4.2 inch monochrome sample (400x300, SSD1683) testing full refresh (2.0s), fast refresh 1 (1.5s) and 2 (1.0s), and a partial refresh clock (single-refresh update matching the vendor package; the clock is drawn sideways by the vendor bitmaps).
- `good_display/GDEY029F52/`: 2.9 inch 4-color sample (296x128, JD79661) testing full refresh (~16s), fast update (~11s), and color fills.
- `good_display/GDEY029F51H/`: 2.9 inch 4-color vendor sample (168x384, JD79667) testing full refresh (~16.3s) and single-color fills. Verified on hardware (unit `FPC-H016 23.09.26`, sticker `029SW-F51H-B2`, lot `N9B8401`). On a mis-shipped GDEY029F52 unit it never draws and every BUSY wait times out.
- `good_display/GDEM0213B74/`: 2.13 inch monochrome sample (250x122, SSD1680Z8) testing fast refresh (~1.5s) and a partial refresh clock. Single `.ino` plus `Ap_29demo.h`, as the vendor ships it.
- `good_display/GDEY0213B74/`: 2.13 inch monochrome sample (250x122, SSD1680Z8) testing full refresh (~3s), fast refresh 1 (~1.5s) and 2 (~1s), and a partial refresh clock.

- `good_display/GDEY075T7/`: 7.5 inch monochrome sample (800x480, UC8179) testing full, fast, 4-gray and a partial refresh clock, from Good Display's `A32-GDEY075T7-FP4G-20241217`.

### 6. Seeed_GFX2 (`Seeed_GFX2/`)

- `Seeed_GFX2/XIAO_GDEY075T7/`: 7.5 inch monochrome (800x480, UC8179) with Seeed's graphics library and its XIAO ePaper Driver Board config. Unlike the other paths, it loads its own waveform and VCOM instead of the panel's factory ones.
- `LVGL/XIAO_GDEY075T7/`: LVGL 9 port of the GxEPD2 GDEY075T7 demo (same six screens) on the 7.5 inch panel (UC8179). LVGL has no e-paper driver, so the sketch has its own flush callback on top of stock `GxEPD2_750_GDEY075T7`, and dither/stripe/checker/hatch patterns are 1-bit tiled images. Needs the sketch-local `lv_conf.h` (see the sketch header for the build flags). Verified on hardware on 2026-12-05, by eye (all six screens).
- `Seeed_GFX2/XIAO_GDEY029F51H/`: 2.9 inch 4-color (168x384 native, 384x168 landscape, JD79667) using stock `Driver_JD79667`, `Board_XIAO_ePaper_Driver`, and an in-sketch 168x384 `BWRY` panel config struct (the library's dynamic resolution token emits `TRES 168x384` without modifying `Seeed_GFX2`).

## Build and Flash Examples

Compile a standard display demo:

```sh
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none GxEPD2/GDEQ0426T82/Demo
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none GxEPD2/GDEY042T81/Demo
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none Adafruit_EPD/XIAO_GDEY042T81
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none good_display/GDEY042T81
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none good_display/GDEY029F52
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none good_display/GDEY029F51H
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none GxEPD2/GDEY029F51H/Demo
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none Adafruit_EPD/XIAO_GDEY029F51H
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none epd_diag_jd7966x_rev
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none good_display/GDEM0213B74
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none good_display/GDEY0213B74
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none GxEPD2/GDEY0213B74/Demo
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none Adafruit_EPD/XIAO_GDEM0213B74
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none Adafruit_EPD/XIAO_GDEY0213B74
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none Waveshare_2in13_V4
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none GxEPD2/GDEY029F52/Demo
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none Adafruit_EPD/XIAO_GDEY029F52
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none Waveshare_2in9g
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none Waveshare_4in2
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none GxEPD2/GDEY075T7/Demo
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none Seeed_GFX2/XIAO_GDEY075T7
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none Seeed_GFX2/XIAO_GDEY029F51H
```

Compile the BLE scanner:

```sh
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=ble_silabs ble_scan
```

Compile a Matter example:

```sh
arduino-cli compile -b SiliconLabs:silabs:xiao_mg24:protocol_stack=matter matter_lightbulb
```

Upload using the Simplicity Commander programmer over USB serial:

```sh
arduino-cli upload -p /dev/cu.usbmodemXXXX -b SiliconLabs:silabs:xiao_mg24:protocol_stack=none -P commander GxEPD2/GDEQ0426T82/Demo
```

Open serial monitor:

```sh
arduino-cli monitor -p /dev/cu.usbmodemXXXX -c baudrate=115200
```

## Hardware and Controller Notes

- BUSY Pin Polarity: The SSD1680 (including the SSD1680Z8), SSD1683, SSD1685, and SSD1677 controllers assert BUSY high when updating (1 = busy, 0 = idle). The UC8253, JD79660, JD79661, JD79667, IST7163, UC8151D, SSD2681, JD79676A, UC8175, and UC8179 controllers assert BUSY low (0 = busy, 1 = idle).
- Panel Orientation: 2.66 inch panels (SSD1680) have the FPC connector positioned so that standard coordinate zero sits at the opposite corner. Each driver applies a 180-degree rotation fix (`DEMO_ROTATION 3` in GxEPD2, `setRotation(2)` in Adafruit_EPD, `EPD_INIT_180` in Good Display, and raster reversal in Waveshare C drivers).
- 4.2" GDEY042T81 / Waveshare 4.2" V2 (SSD1683): Resolution is 400x300 monochrome (50 bytes per row across 300 rows = 15,000 bytes total). BUSY is active high (1 = busy, 0 = idle). Supports full refresh (~2s), fast refresh (1.0s to 1.5s), and partial refresh without full-screen flicker. Supported across all four driver families: stock GxEPD2 (`GxEPD2_420_GDEY042T81`), stock Adafruit_EPD (`ThinkInk_420_Grayscale4_MFGN`), Good Display vendor sample, and Waveshare `epd4in2_V2`.
- 2.9" GDEY029F52 (JD79661): Resolution is 296x128 with 4 native colors (Black, White, Yellow, Red) at 2 bits per pixel (128x296 native raster, 32 bytes per row across 296 rows = 9,472 bytes total). Full refresh takes ~16s and fast refresh ~11s. Not the same panel as GDEY029F51H (168x384, JD79667): read the R70H revision register (`70H`) to tell them apart, `03 02 01` for JD79661AA and `05 02 01` for JD79667AA (a Good Display unit reads with the top bit set, e.g. `83 02 01`). GxEPD2 and Adafruit_EPD have no stock class, so both live in-sketch. Waveshare's current 2.9" (G) is the same 296x128 panel (epd-db still lists the older 168x384 F51H under that name), covered by `Waveshare_2in9g/`.
- 2.9" GDEY029F51H (JD79667, 168x384 native, 384x168 landscape): 4 native colors at 2 bits per pixel (42 bytes per row across 384 rows = 16,128 bytes total), BUSY active low. Different panel from GDEY029F52 despite the same diagonal size and a similar init; the F51H init does not complete on a JD79661 panel (BUSY never releases). Use `epd_diag_jd7966x_rev/` to read which controller a unit has before choosing a sketch (verified replacement unit `FPC-H016 23.09.26`, sticker `029SW-F51H-B2`, lot `N9B8401` reads `R70H = 85 02 01`). Covered across Good Display vendor code (`good_display/GDEY029F51H/`, ~16.3s full refresh), stock GxEPD2 (`GxEPD2_290c_GDEY029F51H`, measured ~15.6s full refresh), Adafruit_EPD subclassing `Adafruit_JD79667` with TRES 168x384 (`Adafruit_EPD/XIAO_GDEY029F51H/`), and Seeed_GFX2 (`Seeed_GFX2/XIAO_GDEY029F51H/`, ~16.5s refresh with an in-sketch 168x384 config struct). Verified on hardware on 2026-12-05.
- 2.13" GDEM0213B74 and GDEY0213B74 (SSD1680Z8): same 250x122 raster, 4,000-byte 1-bit buffer, BUSY active high, full refresh ~3s and partial ~0.3s to 0.4s. They are separate models, so GxEPD2 and Adafruit_EPD have a separate class for each (GxEPD2: different refresh time and fast-update default; Adafruit_EPD: RAM column offset 1 for GDEM, 0 for GDEY). Neither library nor Waveshare's driver reads a model from the panel, so use the class for the panel you have. Waveshare's 2.13" V4 demo drives both; V3 loads a software waveform table and is not the match.
- 2.15" GDEW0215T12 (UC8151D): Resolution is 208x112 monochrome (14 bytes per gate row across 208 gates = 2,912 bytes total). In Adafruit_EPD, rotation 0 provides the native landscape orientation, and partial refresh uses the 0.5s differential waveform LUT across the full 2,912-byte framebuffer without full-screen flicker.
- 1.54" GDEM0154F61H (SSD2681): Resolution is 200x200 with 4 native colors (Black, White, Yellow, Red) at 2 bits per pixel (50 bytes per row, 10,000 bytes total). Full refresh takes ~20s and fast refresh takes ~12-15s. Supported across Good Display vendor code, in-sketch GxEPD2 panel driver (`GxEPD2_154c_GDEM0154F61H`) with `<GxEPD2_4C.h>`, and an in-sketch Adafruit_EPD subclass (`ThinkInk_154_Quadcolor_GDEM0154F61H`) deriving from `Adafruit_JD79661`.
- 2.13" GDEY0213F52 (JD79676A): Resolution is 250x122 (128x250 native RAM, 122 visible) with 4 native colors (Black, White, Yellow, Red) at 2 bits per pixel (32 bytes per row, 8,000 bytes total). Full refresh takes ~11s. Supported across Good Display vendor code, in-sketch GxEPD2 panel driver (`GxEPD2_213c_GDEY0213F52`) with `<GxEPD2_4C.h>`, and an in-sketch Adafruit_EPD subclass (`ThinkInk_213_Quadcolor_GDEY0213F52`) deriving from `Adafruit_JD79661`. Stock GxEPD2 has no F52 class. The GxEPD2 class needs a 40 s BUSY timeout because a refresh takes ~11s. Verified on hardware with `DEMO_ROTATION 1`.
- 2.66" GDEY0266T90H (SSD1685): Resolution is 360x184 (184x360 native RAM, 23 bytes per row, 8,280 bytes total), black/white, 1 bit per pixel. Full refresh ~2s, fast ~1-1.5s, partial ~0.4s. Supported across Good Display vendor code, in-sketch GxEPD2 panel driver (`GxEPD2_266_GDEY0266T90H`) with `<GxEPD2_BW.h>`, and an in-sketch Adafruit_EPD subclass (`ThinkInk_266_Mono_GDEY0266T90H`) deriving from `Adafruit_SSD1680`. Stock GxEPD2 and Adafruit_EPD have no GDEY0266T90H support. Orientation differs from the 152x296 2.66" panels: GxEPD2 uses `DEMO_ROTATION 1` and Adafruit_EPD `setRotation(2)` (both checked on hardware). `GxEPD2_266_GDEY0266T90H` uses data entry `0x03`, not Good Display's `0x01`, and the `0x21` source resolution must be `01` (184), not the power-on `00` (200), or a noise strip appears.
- 1.02" GDEW0102I4FC (UC8175): Resolution is 80x128 monochrome (10 bytes per gate row across 128 gates = 1,280 bytes total). BUSY is active low (0 = busy, 1 = ready/idle). In Adafruit_EPD, the class must be constructed with long axis first `(128, 80)` so `Adafruit_EPD` sets 10 bytes per scanline (80 / 8 = 10) instead of 16, combined with `setRotation(1)` for portrait orientation. The driver overrides `busy_wait()` to poll the hardware BUSY pin directly without sending SPI status commands during refresh.
- 7.5" GDEY075T7 (UC8179): 800x480 black/white, 48,000-byte buffer, BUSY active low. The unit used is Seeed 104990861, a SeekInk/HINK `T075A04` module (`HINK-T075A04-A0`), treated as an alias. Good Display quotes full ~3s, fast ~1.5s, partial ~0.3s; GxEPD2's full update measured ~1.58s on this unit. All five sketches were verified on hardware on 2026-12-04.
- SPI Mutex Guard: In the Silicon Labs Arduino core, `SilabsSPI::beginTransaction()` acquires a FreeRTOS mutex. Re-calling `beginTransaction()` without `endTransaction()` can halt execution.
- Tricolor Refresh Times: Full refresh on tricolor panels takes roughly 20 seconds because of the physical electrophoretic requirements of red pigment particles. Fast and partial updates on tricolor panels still require full-screen cycling.
