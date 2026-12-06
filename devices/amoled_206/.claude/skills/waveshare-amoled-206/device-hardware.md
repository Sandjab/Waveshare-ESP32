# Device Hardware — Waveshare ESP32-S3-Touch-AMOLED-2.06

## Single-MCU Architecture

Single ESP32-S3 with its peripherals on one shared I2C bus and one I2S bus for audio in + out.

```
                ┌─────────────────────────────────────┐
                │          USB Type-C                  │
                │                                      │
                │  ┌─────────────────────────────┐     │
                │  │       ESP32-S3R8             │     │
                │  │       (Single MCU)           │     │
                │  │                              │     │
                │  │ • AMOLED (CO5300 QSPI        │     │
                │  │   410×502)                   │     │
                │  │ • Touch (FT3168 I2C)         │     │
                │  │ • Speaker (ES8311 + PA)      │     │
                │  │ • 2 mics (ES7210, TDM)       │     │
                │  │ • PMIC (AXP2101)             │     │
                │  │ • IMU (QMI8658)              │     │
                │  │ • RTC (PCF85063)             │     │
                │  │ • microSD (SDMMC 1-bit)      │     │
                │  │ • 2 side buttons (PWR/BOOT)  │     │
                │  │ • WiFi + BLE 5               │     │
                │  └─────────────────────────────┘     │
                └─────────────────────────────────────┘
```

### ESP32-S3R8

- **SoC** : ESP32-S3R8 (QFN56, revision v0.2 on our unit) — Xtensa LX7 dual-core @ 240 MHz
- **Flash** : 32 MB external, Quad SPI, GigaDevice (JEDEC `c8 4019`) — read with `esptool flash_id` 2026-12-06
- **PSRAM** : 8 MB, Octal SPI, AP Memory, 3 V (integrated in the R8 package)
- **Connectivity** : WiFi 802.11 b/g/n (2.4 GHz) + Bluetooth 5 LE
- **USB** : Native USB-Serial/JTAG (`cu.usbmodem*`, VID:303A PID:1001)

---

## Complete Pinout

Authoritative source: [`lib/amoled_206_hw/amoled_206_pins.h`](../../../lib/amoled_206_hw/amoled_206_pins.h), taken from the vendor BSP header (`docs/demo-code/esp-idf-bsp/include/bsp/esp32_s3_touch_amoled_2_06.h`) and cross-checked with the Arduino `pin_config.h`.

### Display — CO5300 (QSPI)

| Signal | GPIO | Notes |
|---|---|---|
| CLK | 11 | QSPI clock |
| CS | 12 | Chip select |
| D0–D3 | 4, 5, 6, 7 | Data lines |
| RST | 8 | Own reset (not shared with touch) |

Visible area 410×502 starts at column 22 (0x16) of the CO5300 RAM.

### Touch — FT3168

| Signal | GPIO | Notes |
|---|---|---|
| SDA | 15 | I2C bus (shared) |
| SCL | 14 | I2C bus (shared) |
| INT | 38 | Touch interrupt |
| RST | 9 | Touch reset |

The vendor BSP drives it with `esp_lcd_touch_ft5x06`.

### Audio I2S (shared bus, ES8311 + ES7210)

| Signal | GPIO | Notes |
|---|---|---|
| MCLK | 16 | Master clock (common) |
| BCLK | 41 | Bit clock (common) |
| WS / LRCK | 45 | Word select (common) |
| DOUT | 40 | Speaker out (ES8311 playback, standard I2S) |
| DIN | 42 | Microphones in (ES7210, **TDM 4 slots**) |
| PA enable | 46 | HIGH = speaker amp ON |

ES7210 slots per the vendor BSP masks : `MIC1_FL`, `MIC2_FR`, `MIC3_RE`, `MIC4_NA`; the connected mask is MIC1 | MIC2 | MIC3. The XiaoZhi port for this board sets `AUDIO_INPUT_REFERENCE true` and `CONFIG_USE_DEVICE_AEC=y`.

**Measured 2026-12-06 on `amoled206`** (throwaway test: 2 s of pseudo-random noise played through the ES8311 while recording the 4 TDM channels from `esp_codec_dev` at 16 kHz, `channel = 4`, `channel_mask = 0`, ES7210 with MIC1–MIC4 selected, input gain 24 dB, output volume 60; once with the speaker amp off (GPIO 46 low), once on) : **channel 1 is an electrical reference of the speaker signal** — present and identical with the amp off or on (−40.5 dBFS, normalised correlation −0.59, i.e. inverted); **channels 0 and 2 are the two microphones** (noise floor −68 dBFS amp off, −20 dBFS amp on, 3–4 samples = 0.2 ms behind the reference); **channel 3 is empty** (−92 dBFS). This matches XiaoZhi reading channels 0 (mic) + 1 (reference). Software echo cancellation (ESP-SR AFE) is therefore possible in principle — not tried yet. The channel order is `esp_codec_dev`'s, not the vendor `MIC*` mask order.

### SD card (SDMMC 1-bit)

| Signal | GPIO |
|---|---|
| CLK | 2 |
| CMD | 1 |
| D0 | 3 |

### I2C bus (shared)

All I2C peripherals on SDA:15 / SCL:14 — typical addresses, to confirm at first I2C scan :

| Device | Typical address | Function |
|---|---|---|
| FT3168 | 0x38 | Capacitive touch |
| AXP2101 | 0x34 | PMIC |
| QMI8658 | 0x6B | 6-axis IMU |
| PCF85063 | 0x51 | RTC |
| ES8311 | 0x18 | Playback codec ctrl |
| ES7210 | 0x40 | Mic ADC ctrl |

---

## ICs and Interfaces

| IC | Function | Interface | Notes |
|---|---|---|---|
| **CO5300** | AMOLED driver | QSPI | Same IC as the 1.75C; 410×502 here; driven through the shared `esp_lcd_sh8601` host |
| **FT3168** | Capacitive touch | I2C | Same IC as the AMOLED 1.8 |
| **ES8311** | Audio playback codec | I2S + I2C | Same chip as AMOLED 1.8 / 1.75C |
| **ES7210** | 4-channel mic ADC | I2S (TDM) + I2C | Same chip as the 1.75C |
| **AXP2101** | PMIC | I2C | Same as AMOLED 1.8 / 1.75C |
| **QMI8658** | 6-axis IMU | I2C | Same as AMOLED 1.8 / 1.75C |
| **PCF85063** | RTC | I2C | Same as AMOLED 1.8 |

---

## Key Differences vs other monorepo devices

| Aspect | AMOLED 2.06 (this) | AMOLED 1.75C | AMOLED 1.8 |
|---|---|---|---|
| Display IC | CO5300 (410×502 rect.) | CO5300 (466² round) | SH8601 (368×448) |
| Column offset | 22 | 6 | 0 |
| Touch IC | FT3168 | CST9217 | FT3168 |
| Audio chain | ES8311 + ES7210 + speaker | ES8311 + ES7210 + speaker | ES8311 + speaker |
| Mics | 2 (via ES7210) | 2 (via ES7210) | 1 |
| I/O expander | None | None | XCA9554 |
| SD card | SDMMC 1-bit | None | SDMMC 1-wire |
| RTC | PCF85063 | — | PCF85063 |
| Flash | **32 MB** (measured) | 16 MB per its docs, unverified (its factory image is 32 MB) | 16 MB |
| LCD RST | GPIO 8 | GPIO 2 (shared with touch) | Via XCA9554 |

---

## Caveats

- **Pins differ from the 1.75C** despite the same display IC — never reuse `amoled_175c_pins.h`.
- **Audio I2S shared between two codecs** with TX in standard mode and RX in TDM (vendor `bsp_audio_init_tx_std_rx_tdm`). Mind it when porting the 1.75C audio code.
- **Brightness** : the vendor init table leaves `0x51 = 0x00` (black) and raises it later; our `amoled_206_lcd_init.h` sets `0xD0` directly.
- **Factory firmware on our unit is older than the vendor's current one** — see `firmware/README.md`.
