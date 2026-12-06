# amoled_hw — Device-Specific Library

## Files

| File | Role |
|------|------|
| `amoled_pins.h` | GPIO definitions (LCD QSPI, touch I2C, audio I2S, SD SDMMC, PA enable) |
| `amoled_lcd_init.h` | SH8601 init command table `lcd_init_cmds` (copied from the Waveshare ESP-IDF example, includes SLPOUT) |
| `amoled_display.h` | One-liner display init for the SH8601 QSPI AMOLED (header-only) |

## Init pattern

- **Raw display**: `#include "amoled_display.h"` → `amoled_display_init()`

`amoled_display.h` is header-only (`static inline`), matching the pattern used by `knob_display.h` and `guition_display.h`.

## Specifics vs Knob / Guition

- **No direct LCD RST GPIO** — the reset signal is routed via the XCA9554 I/O expander (I2C 0x20). `amoled_display_init()` passes `reset_gpio_num = -1` to the driver and calls `amoled_xca9554_lcd_reset()` first: it configures P0, P1, P2 and P6 as outputs (register 0x03 = `0xB8`, so P3, P4, P5 and P7 stay inputs), drives them LOW for 20 ms then HIGH — the same sequence as the vendor demo `13_LVGL_Widgets`.
- **No PWM backlight** — AMOLED is self-emitting. Brightness is set via SH8601 command `0x51` (Write Display Brightness, 0..255), inside `amoled_display_init()`.
- **Custom init command table** — `lcd_init_cmds` in `amoled_lcd_init.h` is passed through `sh8601_vendor_config_t`. The driver's `vendor_specific_init_default` is not used: it omits SLPOUT and leaves the panel asleep.
