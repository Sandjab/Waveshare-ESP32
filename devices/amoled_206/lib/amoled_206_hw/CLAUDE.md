# amoled_206_hw — Device-Specific Library

## Files

| File | Role |
|------|------|
| `amoled_206_pins.h` | GPIO definitions (LCD QSPI, shared I2C bus, touch, audio I2S, PA enable, SD, BOOT) |
| `amoled_206_lcd_init.h` | CO5300 init command sequence (derived from the vendor BSP `lcd_init_cmds`) |
| `amoled_206_display.h` | One-liner display init (header-only): SPI bus + panel IO + CO5300 init + 22-col `set_gap` to align the visible 410 columns inside the CO5300 RAM |

## Init pattern

- **Raw display** (no LVGL): `#include "amoled_206_display.h"` → `amoled_206_display_init()`

The shared `esp_lcd_sh8601` driver from `shared/lib/qspi_panel/` is reused as a generic QSPI host (same as the AMOLED 1.75C and the vendor BSP, which also drives this CO5300 through `esp_lcd_new_panel_sh8601`) — we just inject our CO5300 `init_cmds` via `sh8601_vendor_config_t`.

## Specifics vs AMOLED 1.75C (the other CO5300 board)

- **Rectangular 410×502** instead of round 466×466.
- **22-column offset** (`set_gap(22, 0)`) instead of 6.
- **Different pins** : LCD CLK 11 (not 38), LCD RST 8 (not 2), touch RST 9 / INT 38, I2S BCK 41 / DI 42 / DO 40.
- **Touch IC** : FT3168 (as on the AMOLED 1.8), not CST9217.
- **SD card** (SDMMC 1-bit) and **PCF85063 RTC** present; neither exists on the 1.75C.
- **32 MB flash**, measured with `esptool flash_id` (the 1.75C docs say 16 MB, unmeasured; its factory image is 32 MB).
