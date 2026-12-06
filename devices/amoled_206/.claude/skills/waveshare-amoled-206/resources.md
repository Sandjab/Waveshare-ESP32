# Resources — Waveshare ESP32-S3-Touch-AMOLED-2.06

## Official Waveshare

| Resource | URL |
|---|---|
| **Documentation Platform** | https://docs.waveshare.com/ESP32-S3-Touch-AMOLED-2.06 |
| **Product page** | https://www.waveshare.com/esp32-s3-touch-amoled-2.06.htm |
| **GitHub repo** (ESP-IDF + Arduino demos, firmware, schematic) | https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-2.06 |
| **BSP component** (ESP-IDF registry) | `waveshare/esp32_s3_touch_amoled_2_06` |
| **Schematic** (archived locally) | [`docs/schematics/ESP32-S3-Touch-AMOLED-2.06-Schematic-V1.0.pdf`](../../../docs/schematics/ESP32-S3-Touch-AMOLED-2.06-Schematic-V1.0.pdf) |
| **Factory firmware** (archived locally) | [`devices/amoled_206/firmware/`](../../../firmware/) — `FactoryOnly_20261016.bin` (16 MB) with restore procedure |
| **Reference sources** (archived locally) | [`docs/demo-code/`](../../../docs/demo-code/) — pin config, HelloWorld, BSP `.c`/`.h` |

## GitHub Demos to Mine

`examples/arduino/examples/` (Arduino-ESP32 3.3.11) :

| Demo | What to extract |
|---|---|
| `01_HelloWorld` | Minimal `Arduino_CO5300` init (col_offset1 = 22) |
| `02_GFX_AsciiTable` | Basic drawing + font usage |
| `03_LVGL_PCF85063_simpleTime` | RTC over I2C, LVGL clock |
| `04_LVGL_QMI8658_ui` | IMU readings + LVGL |
| `05_LVGL_AXP2101_ADC_Data` | PMIC over I2C, battery telemetry |
| `06_LVGL_Arduino_v9` | LVGL 9 |
| `07_LVGL_SD_Test` | SD card |
| `08_ES8311` | Playback codec |

`examples/esp-idf/` (ESP-IDF 5.5.5 and 6.0.2) : `01_AXP2101`, `02_lvgl_demo_v9`, `03_esp-brookesia`, `04_Immersive_block`, `05_Spec_Analyzer` (microphones), `06_videoplayer` (SD + audio). The factory firmware source is `examples/factory`.

The XiaoZhi port for this board is already in the monorepo : `devices/epaper_154g/docs/demo-code/XiaoZhi/01_Example/xiaozhi-esp32/main/boards/waveshare-s3-touch-amoled-2.06/`.

## IC Datasheets

Already in the monorepo (not duplicated here) :

| IC | Location |
|---|---|
| **ES8311** | `devices/amoled/docs/datasheets/ES8311.DS.pdf` (+ user guide) |
| **FT3168** | `devices/amoled/docs/datasheets/FT3168.pdf` |
| **AXP2101** | `devices/amoled/docs/datasheets/X-power-AXP2101_SWcharge_V1.0.pdf` |
| **QMI8658** | `devices/amoled/docs/datasheets/QMI8658C.pdf` |
| **PCF85063** | `devices/amoled/docs/datasheets/PCF85063A.pdf` |

Missing, to fetch into `docs/datasheets/` on first need : **CO5300** (AMOLED driver), **ES7210** (Everest Semi 4-channel ADC).

## Libraries (used in vendor demos)

| Library | Purpose |
|---|---|
| **Arduino_GFX** | Display driver — provides `Arduino_CO5300` |
| **Arduino_DriveBus** | I2C/SPI bus abstraction used by Arduino_GFX |
| **LVGL** | UI framework (vendor demos use v8 and v9) |
| **XPowersLib** | AXP2101 PMIC driver |
| **SensorLib** | QMI8658 IMU, PCF85063 RTC |
