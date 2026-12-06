---
name: waveshare-amoled-206
description: Development reference for Waveshare ESP32-S3-Touch-AMOLED-2.06 (rectangular 2.06" watch form factor). Use when working with this device, its AMOLED display (CO5300 QSPI 410×502), touch (FT3168), audio (ES8311 playback + ES7210 4-channel mic ADC), power (AXP2101), IMU (QMI8658), RTC (PCF85063), SD card, or restoring the factory firmware.
---

# Waveshare ESP32-S3-Touch-AMOLED-2.06

## Quick Reference Card

| Spec | Value |
|---|---|
| **MCU** | ESP32-S3R8 — Xtensa LX7 dual-core 240 MHz, WiFi + BLE 5 |
| **Flash / PSRAM** | **32 MB** Flash (Quad SPI, GigaDevice) / 8 MB PSRAM (Octal SPI) — read with esptool 2026-12-06 |
| **Display** | 2.06" rectangular AMOLED, **410×502**, **CO5300** QSPI, 22-column RAM offset |
| **Touch** | **FT3168** capacitive, I2C (shared bus) |
| **Audio Out** | ES8311 codec → on-board speaker (PA enable on GPIO 46) |
| **Audio In** | Two microphones via **ES7210** (4 TDM channels : 0 and 2 = mics, **1 = electrical speaker reference**, 3 = empty — measured 2026-12-06) |
| **Power** | AXP2101 PMIC, I2C — USB-C 5 V / Li-ion |
| **IMU** | QMI8658 6-axis (accel + gyro), I2C |
| **RTC** | PCF85063, I2C |
| **Storage** | microSD, SDMMC 1-bit |
| **USB** | Type-C, native USB CDC/JTAG (VID:303A PID:1001) |
| **Buttons** | BOOT (GPIO 0) + PWR (on the AXP2101) |
| **Framework** | PlatformIO (Arduino, pioarduino 51.03.07) |

## GPIO Quick Reference (from `amoled_206_pins.h`)

| Function | GPIOs | Notes |
|---|---|---|
| Display (CO5300) | CLK:11 CS:12 D0:4 D1:5 D2:6 D3:7 RST:8 | QSPI |
| Touch (FT3168) | SDA:15 SCL:14 INT:38 RST:9 | I2C |
| Audio out (ES8311) | DOUT:40 | I2S, shares MCK/BCK/WS with ES7210 |
| Audio in (ES7210) | MCK:16 BCK:41 WS:45 DIN:42 | TDM 4 slots |
| Speaker PA | PA:46 | HIGH = amp enabled |
| SD card | CLK:2 CMD:1 D0:3 | SDMMC 1-bit |
| I2C bus | SDA:15 SCL:14 | Shared : FT3168, AXP2101, QMI8658, PCF85063, ES8311-ctrl, ES7210-ctrl |
| BOOT | 0 | |

## Flash (from monorepo root)

```bash
./build.sh amoled_206 Basic_Blink            # macOS / Linux
./build.sh amoled_206 Basic_Blink --upload   # + flash
```

```powershell
.\build.ps1 amoled_206 Basic_Blink           # Windows
.\build.ps1 amoled_206 Basic_Blink -Upload
```

## Progressive Disclosure Index

1. **[esp32-platform.md](../../../../.claude/skills/waveshare-esp32/esp32-platform.md)** — PlatformIO setup, toolchain, common libraries (reusable across all monorepo devices)
2. **[device-hardware.md](device-hardware.md)** — Architecture, complete pinout, ICs, audio chain, differences with the other boards
3. **[resources.md](resources.md)** — Official links (vendor repo + docs), datasheets, factory firmware

## Status

See `devices/amoled_206/CLAUDE.md` § Status (kept there only, to avoid two copies drifting).
