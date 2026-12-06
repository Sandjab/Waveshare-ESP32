# Waveshare ESP32-S3-Touch-AMOLED-2.06

<img src="docs/images/ESP32-S3-Touch-AMOLED-2.06.jpg" width="200" alt="ESP32-S3-Touch-AMOLED-2.06">

Dev repo pour le [Waveshare ESP32-S3-Touch-AMOLED-2.06](https://www.waveshare.com/esp32-s3-touch-amoled-2.06.htm) — montre rectangulaire 410×502 (CO5300 QSPI), tactile FT3168, audio (ES8311 + ES7210, deux micros), PMIC AXP2101, IMU QMI8658, RTC PCF85063, microSD, haut-parleur intégré. ESP32-S3R8, **flash 32 Mo**.

## Projets

| Projet | Description | Périphériques utilisés |
|--------|-------------|------------------------|
| [Basic_Blink](projects/Basic_Blink/) | Écran clignotant vert/rouge | Display CO5300 QSPI |

D'autres exemples de référence vendor sont sur GitHub : [waveshareteam/ESP32-S3-Touch-AMOLED-2.06](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-2.06/tree/main/examples) (Arduino + ESP-IDF).

## Structure

```
devices/amoled_206/
├── lib/
│   └── amoled_206_hw/              # Lib device-specific (pins, init CO5300, display init)
├── projects/
│   └── Basic_Blink/                 # Premier projet (écran)
├── firmware/                        # Factory firmware archive
└── docs/
    ├── images/                      # Photo vendor
    ├── schematics/                  # PDF vendor
    ├── datasheets/                  # (voir resources.md : la plupart sont dans devices/amoled/)
    └── demo-code/                   # Extraits du dépôt Waveshare (brochage, BSP, HelloWorld)
```

## Build et flash

```powershell
# Windows
.\build.ps1 amoled_206                                 # Build tous les projets
.\build.ps1 amoled_206 Basic_Blink                     # Build un projet seul
.\build.ps1 amoled_206 Basic_Blink -Upload             # Build + flash (auto-detect port)
.\build.ps1 amoled_206 Basic_Blink -Upload -Port COM13 -Monitor
.\build.ps1 amoled_206 -Clean
```

```bash
# macOS / Linux
./build.sh amoled_206                                  # Build tous les projets
./build.sh amoled_206 Basic_Blink                      # Build un projet seul
./build.sh amoled_206 Basic_Blink --upload             # Build + flash (auto-detect port)
./build.sh amoled_206 Basic_Blink --upload --port /dev/cu.usbmodem* --monitor
./build.sh amoled_206 --clean
```

## Périphériques

| IC | Fonction | Interface |
|----|----------|-----------|
| CO5300 | AMOLED QSPI 410×502 | QSPI |
| FT3168 | Touch capacitif | I2C (bus partagé) |
| ES8311 | Codec audio playback | I2S + I2C |
| ES7210 | ADC 4 voies pour les micros (TDM) | I2S + I2C |
| AXP2101 | PMIC (batterie, charging, ADC) | I2C |
| QMI8658 | IMU 6 axes (accel + gyro) | I2C |
| PCF85063 | Horloge temps réel | I2C |
| — | microSD | SDMMC 1-bit |
