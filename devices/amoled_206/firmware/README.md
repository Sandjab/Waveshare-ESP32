# Restauration du firmware d'usine — ESP32-S3-Touch-AMOLED-2.06

Procédure pour remettre la carte dans un état d'usine — typiquement après avoir flashé un de nos projets.

Deux images existent, et elles ne sont **pas** le même programme :

| Image | Où | Ce que c'est |
|---|---|---|
| `ESP32-S3-Touch-AMOLED-2.06_FactoryOnly_20261016.bin` | ce dossier (suivi par git) | Le programme d'usine **actuel** de Waveshare, téléchargé de leur dépôt le 2026-12-06 |
| `amoled206-sauvegarde-complete-20261206.bin` | `inbox/amoled_206/` (ignoré par git, local seulement) | Lecture complète des 32 Mo de **notre** montre (`amoled206`) avant le premier flash, le 2026-12-06 |

## Image Waveshare (ce dossier)

| Champ | Valeur |
|---|---|
| Nom | `ESP32-S3-Touch-AMOLED-2.06_FactoryOnly_20261016.bin` |
| Taille | 16 777 216 octets (16 Mo) |
| SHA-256 | `a70e1c14228a6a8ae4f53b1a11fbe356c0043a5c64365820a6f32497a248aa51` |
| Source | [`waveshareteam/ESP32-S3-Touch-AMOLED-2.06/firmware`](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-2.06/tree/main/firmware) — dépôt officiel Waveshare ; source du programme dans `examples/factory` |
| Version | Suffixe `20261016` (« la date dans le nom est sa version », README Waveshare) |
| Format | Image **merged** à flasher à **`0x0`** (README Waveshare) |

Table de partitions de ce programme (copie dans [`../docs/demo-code/factory-partitions.csv`](../docs/demo-code/factory-partitions.csv)) : `nvsfactory` (200K @ 0x9000) — `nvs` (840K @ 0x3B000) — `otadata` (8K @ 0x10D000) — `phy_init` (4K @ 0x10F000) — `model` (0xF0000 @ 0x110000) — `factory` (8M @ 0x200000) — `storage` (6M @ 0xA00000).

**Pas encore essayée sur notre montre.** Waveshare recommande d'effacer la flash avant (`erase_flash`), parce que sa table de partitions diffère de celle d'un de nos projets.

## Sauvegarde de notre montre (`inbox/`)

| Champ | Valeur |
|---|---|
| Taille | 33 554 432 octets (32 Mo, flash entière, `read_flash 0 0x2000000`) |
| SHA-256 | `7b8504d6c4ef025aad0fbc10e32f6332a7efbe9c2ef8e41d0cbb7f694c3afc39` |
| Programme | `phone_s3_box_3` v0.4.2-92-g5c6be6c-dirty, ESP-IDF v5.5.1, compilé le 4 nov. 2025 (démo ESP-Brookesia « téléphone ») |

Table de partitions lue dans la sauvegarde : `nvs` (24K @ 0x9000) — `otadata` (8K @ 0xF000) — `phy_init` (4K @ 0x11000) — `model` (952K @ 0x12000) — `factory` (9M @ 0x100000) — `ota_0` (6M @ 0xA00000) — `ota_1` (6M @ 0x1000000) — `storage` (6M @ 0x1600000).

**Pourquoi hors de git** : sa partition `nvs` contient des réglages Wi-Fi (clés `ap.ssid`, `ap.passwd`, `wifi`… relevées le 2026-12-06 ; valeurs non lues). Ce dépôt est publié sur GitHub.

## Pré-requis

PlatformIO Core installé (voir [docs/install/macos.md](../../../docs/install/macos.md) ou [windows.md](../../../docs/install/windows.md)) — on utilise le `python` + `esptool.py` embarqués dans `~/.platformio/penv/`.

## Commande

### macOS / Linux

```bash
ESPTOOL="$HOME/.platformio/penv/bin/python $HOME/.platformio/packages/tool-esptoolpy/esptool.py"

# Image Waveshare
$ESPTOOL --chip esp32s3 --port /dev/cu.usbmodem* erase_flash
$ESPTOOL --chip esp32s3 --port /dev/cu.usbmodem* --baud 921600 \
    write_flash 0x0 devices/amoled_206/firmware/ESP32-S3-Touch-AMOLED-2.06_FactoryOnly_20261016.bin

# ou notre sauvegarde exacte (32 Mo, ~8 min en lecture, l'écriture est compressée)
$ESPTOOL --chip esp32s3 --port /dev/cu.usbmodem* --baud 921600 \
    write_flash 0x0 inbox/amoled_206/amoled206-sauvegarde-complete-20261206.bin
```

### Windows (PowerShell)

```powershell
& "$env:USERPROFILE\.platformio\penv\Scripts\python.exe" `
    "$env:USERPROFILE\.platformio\packages\tool-esptoolpy\esptool.py" `
    --chip esp32s3 --port COM<n> --baud 921600 `
    write_flash 0x0 devices\amoled_206\firmware\ESP32-S3-Touch-AMOLED-2.06_FactoryOnly_20261016.bin
```

## Pour re-flasher l'un de nos projets ensuite

```bash
./build.sh amoled_206 <projet> --upload
```
