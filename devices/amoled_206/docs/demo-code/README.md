# Code de démo — extraits du dépôt Waveshare

Fichiers recopiés le 2026-12-06 depuis [`waveshareteam/ESP32-S3-Touch-AMOLED-2.06`](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-2.06) (branche `main`, licence Apache 2.0, voir `esp-idf-bsp/LICENSE`). Seuls les fichiers qui servent de référence au brochage et à l'init de l'écran sont gardés ; le dépôt complet fait ~170 Mo.

| Fichier | Origine dans le dépôt Waveshare | Sert à |
|---|---|---|
| `arduino/pin_config.h` | `examples/arduino/libraries/board_config/pin_config.h` | Brochage côté Arduino |
| `arduino/01_HelloWorld.ino` | `examples/arduino/examples/01_HelloWorld/` | Init `Arduino_CO5300` (col_offset1 = 22) |
| `esp-idf-bsp/esp32_s3_touch_amoled_2_06.c` | `examples/factory/components/waveshare__esp32_s3_touch_amoled_2_06/` | Table d'init CO5300, `set_gap(0x16, 0)`, I2S TDM de l'ES7210, tactile ft5x06 |
| `esp-idf-bsp/include/bsp/esp32_s3_touch_amoled_2_06.h` | même composant, `include/bsp/` | Brochage `BSP_*`, masques des micros de l'ES7210 |
| `esp-idf-bsp/LICENSE` | même composant | Licence |
| `factory-partitions.csv` | `examples/factory/partitions.csv` | Table de partitions du programme d'usine actuel de Waveshare |

Le composant BSP est aussi publié sur le registre ESP-IDF : `waveshare/esp32_s3_touch_amoled_2_06`.
