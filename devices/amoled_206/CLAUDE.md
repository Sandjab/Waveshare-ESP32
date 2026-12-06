# Waveshare ESP32-S3-Touch-AMOLED-2.06

Rectangular 2.06" AMOLED watch-form-factor dev board with CO5300 QSPI display (410×502), FT3168 touch, ES8311 audio codec + ES7210 4-channel mic ADC (two microphones), AXP2101 PMIC, QMI8658 6-axis IMU, PCF85063 RTC, microSD slot and an on-board speaker. ESP32-S3R8 (**32 MB** Flash, 8 MB Octal PSRAM).

## Skill

For hardware details, pinout, and conventions, invoke the `waveshare-amoled-206` skill (entry: `.claude/skills/waveshare-amoled-206/SKILL.md`).

## Repo Structure

```
devices/amoled_206/
├── .claude/skills/waveshare-amoled-206/   # Device skill
├── lib/amoled_206_hw/                     # Pins, CO5300 init, display init
├── projects/Basic_Blink/                  # First project (display)
├── firmware/                              # Factory firmware archive
└── docs/
    ├── images/                            # Vendor photo
    ├── schematics/                        # Schematic PDF from vendor repo
    ├── datasheets/                        # (empty: most datasheets live in devices/amoled/docs/datasheets/)
    └── demo-code/                         # Vendor extracts: pin_config.h, HelloWorld, BSP .c/.h
```

## Gotchas

- **Same display IC as the 1.75C, different everything else** : 410×502 rectangular, 22-column RAM offset (not 6), LCD CLK on GPIO 11 and RST on GPIO 8, own touch reset (GPIO 9). Never reuse `amoled_175c_*` headers.
- **Touch is an FT3168** (like the AMOLED 1.8), not the 1.75C's CST9217. The vendor BSP uses the `esp_lcd_touch_ft5x06` driver.
- **Audio I2S is shared** between ES8311 (playback, DOUT GPIO 40, standard I2S) and ES7210 (microphones, DIN GPIO 42, **TDM 4 slots**). MCK 16 / BCK 41 / WS 45 are common. Vendor slot names : `MIC1_FL`, `MIC2_FR`, `MIC3_RE`, `MIC4_NA`. Read through `esp_codec_dev` (4 channels), **channel 1 is an electrical speaker reference, channels 0 and 2 are the microphones, channel 3 is empty** (measured 2026-12-06, details in the skill's device-hardware.md).
- **32 MB flash** : use a 32 MB partition table (`large_littlefs_32MB.csv` from Arduino-ESP32; there is no `default_32MB.csv`).
- **Vendor init leaves the panel black** (`0x51 = 0x00`) until `bsp_display_brightness_set()`; our init table sets `0xD0` directly.
- **Single-MCU**, native USB-Serial/JTAG (`cu.usbmodem*`, VID:303A PID:1001). After a reset the port disappears for a moment : an esptool call right after another one may fail with `Device not configured` — wait for the port, then retry (seen 2026-12-06).

## Display driver

The CO5300 is driven through the **shared `esp_lcd_sh8601`** host in `shared/lib/qspi_panel/` (the vendor BSP does the same, `esp_lcd_new_panel_sh8601`). The CO5300 init lives in `lib/amoled_206_hw/amoled_206_lcd_init.h`; the visible 410 columns start at column 22 of the CO5300 RAM, handled by `esp_lcd_panel_set_gap(panel, 22, 0)` in `amoled_206_display_init()` (vendor BSP : `set_gap(0x16, 0)`; vendor Arduino HelloWorld : `col_offset1 = 22`).

## Status

- Added 2026-12-06. Unit enrolled in `devices.local.yaml` as `amoled206`.
- `Basic_Blink` flashed and verified 2026-12-06 on `amoled206` — green/red full-screen blink, clean edges (no stray band), so the 22-column `set_gap` is right. Orientation (MADCTL left at its default) not checked : plain colours cannot show it.
- Factory firmware : the vendor's current image is archived in [`firmware/`](firmware/); the exact image read from our unit before the first flash is kept locally in `inbox/amoled_206/` (its NVS holds Wi-Fi settings). Neither restore has been tried yet — see [`firmware/README.md`](firmware/README.md).
- Touch / audio / IMU / PMIC / RTC / SD : not yet exercised by our code. The factory demo on our unit initialised ES8311, ES7210 (MIC1 + MIC2), QMI8658 and the display (boot log 2026-12-06); the SD mount failed with no card inserted.
