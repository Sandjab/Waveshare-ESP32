#pragma once

// Waveshare ESP32-S3-Touch-AMOLED-2.06 — pin map.
// Source: the vendor board support package, copied in
// docs/demo-code/esp-idf-bsp/include/bsp/esp32_s3_touch_amoled_2_06.h
// (GitHub waveshareteam/ESP32-S3-Touch-AMOLED-2.06, examples/factory/components/
// waveshare__esp32_s3_touch_amoled_2_06), cross-checked against the Arduino
// docs/demo-code/arduino/pin_config.h. Both agree on every pin below.

// --- LCD (QSPI CO5300, 410x502 rectangular AMOLED) ---
#define PIN_LCD_CS    12
#define PIN_LCD_CLK   11
#define PIN_LCD_D0    4
#define PIN_LCD_D1    5
#define PIN_LCD_D2    6
#define PIN_LCD_D3    7
#define PIN_LCD_RST   8

#define LCD_H_RES     410
#define LCD_V_RES     502
#define LCD_BPP       16
#define LCD_COL_OFFSET 22   // visible area starts at column 0x16 of the CO5300 RAM (vendor set_gap(0x16, 0))

// --- I2C shared bus (touch + AXP2101 + QMI8658 + PCF85063 + ES8311 ctrl + ES7210 ctrl) ---
#define PIN_I2C_SDA   15
#define PIN_I2C_SCL   14

// --- Touch (FT3168, driven by the ft5x06 driver in the vendor BSP) ---
#define PIN_TP_INT    38
#define PIN_TP_RST    9

// --- Audio I2S (shared by ES8311 playback codec + ES7210 4-channel mic ADC) ---
#define PIN_I2S_MCK   16
#define PIN_I2S_BCK   41
#define PIN_I2S_WS    45    // LRCK
#define PIN_I2S_DI    42    // microphones via ES7210 (TDM, 4 slots)
#define PIN_I2S_DO    40    // speaker via ES8311
#define PIN_PA_EN     46    // speaker amp enable (HIGH = on)

// --- SD card (SDMMC 1-bit) ---
#define PIN_SD_CLK    2
#define PIN_SD_CMD    1
#define PIN_SD_D0     3

// --- Buttons ---
#define PIN_BOOT      0     // BOOT button; PWR button goes to the AXP2101
