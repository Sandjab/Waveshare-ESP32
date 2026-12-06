#pragma once

#include "esp_lcd_sh8601.h"

// CO5300 init sequence for the Waveshare ESP32-S3-Touch-AMOLED-2.06.
//
// Derived from the vendor BSP table (lcd_init_cmds in
// docs/demo-code/esp-idf-bsp/esp32_s3_touch_amoled_2_06.c), trimmed to the
// bytes we need, with the brightness set here instead of later.
//
// We re-use the shared `esp_lcd_sh8601` driver as a generic QSPI host
// (same as the AMOLED 1.75C). The driver already sends MADCTL (0x36) and
// COLMOD (0x3A) before iterating this table, so we don't repeat them.
//
// Sequence:
//   1. 0x11 SLPOUT          + 120 ms wait
//   2. 0xC4 SPIMODECTL=0x80 force the panel into QSPI mode
//   3. 0x53 WCTRLD1 = 0x20  brightness control on
//   4. 0x63 HBM brightness = 0xFF
//   5. 0x51 brightness = 0xD0 (the vendor sends 0x00 here, then raises it
//      with bsp_display_brightness_set(); we have no such step)
//
// Not kept from the vendor table: 0x44/0x35 (tearing-effect line, unused
// here) and 0x2A/0x2B (column/row window, re-sent by the driver on every
// draw_bitmap, the column offset coming from esp_lcd_panel_set_gap).
// DISPON (0x29) is sent by `esp_lcd_panel_disp_on_off(panel, true)` in
// amoled_206_display_init().

static const sh8601_lcd_init_cmd_t lcd_init_cmds[] = {
    {0x11, NULL,                  0, 120},
    {0xC4, (uint8_t[]){0x80},     1,   0},
    {0x53, (uint8_t[]){0x20},     1,  10},
    {0x63, (uint8_t[]){0xFF},     1,  10},
    {0x51, (uint8_t[]){0xD0},     1,  10},
};
