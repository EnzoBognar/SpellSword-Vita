# Spell Sword — PS Vita

[English](README.md) | [Português Brasileiro](README.pt-BR.md)

An unofficial native PS Vita port of Spell Sword (2012).

**Ported by Boggy**

## Project Status

- Current version: 0.9.0
- Status: Pre-release development
- Version 1.0.0: Pending final artwork and stability testing

## About

Spell Sword is a pixel-art action-platforming game featuring
magical cards, equipment upgrades, missions and endless
survival arenas.

This project brings the original Android game to the
PlayStation Vita with adapted controls, interface, audio
and performance optimizations.

## Features

- Native PS Vita physical controls
- Touchscreen support for menu navigation
- Custom pixel-art PlayStation button icons
- Optimized gameplay and loading times
- Optimized audio playback
- Missions and Endless modes
- Equipment shop
- Persistent save data
- Optional cheats
- Save data reset functionality
- Optional diagnostic logging, disabled by default

## Requirements

- Homebrew-enabled PlayStation Vita
- VitaShell
- Compatible Spell Sword Android APK v1.0.5 (armeabi)
- Python 3.8 or newer
- FFmpeg

Original game files are not included.
You must provide your own legally obtained copy of the game.

## Preparing Game Data

Download or clone this repository and place your APK
inside the tools directory.

### Windows

Open PowerShell and install the required dependencies:

```powershell
winget install -e --id Python.Python.3.12
winget install -e --id Gyan.FFmpeg
```

Restart PowerShell and verify the installation:

```powershell
py -3 --version
ffmpeg -version
```

From the repository directory, run:

```powershell
cd tools
py -3 prepare_spellsword.py "Spell_Sword_v1.0.5_armeabi.apk"
```

### Linux

Ubuntu and Debian:

```bash
sudo apt update
sudo apt install python3 ffmpeg
```

Fedora:

```bash
sudo dnf install python3 ffmpeg
```

Arch Linux:

```bash
sudo pacman -S python ffmpeg
```

From the repository directory, run:

```bash
cd tools
python3 prepare_spellsword.py "Spell_Sword_v1.0.5_armeabi.apk"
```

### macOS

Using Homebrew:

```bash
brew install python ffmpeg
```

From the repository directory, run:

```bash
cd tools
python3 prepare_spellsword.py "Spell_Sword_v1.0.5_armeabi.apk"
```

The APK filename may be different.
Adjust the command accordingly.

The preparation tool automatically validates the APK,
extracts the ARM library and original game resources,
and converts the required audio files.

## Installation on PS Vita

Once a compatible VPK is available:

1. Prepare the game data using the instructions above.
2. Transfer the generated spellsword directory to ux0:data/.
3. Transfer the VPK to your PS Vita.
4. Install the VPK using VitaShell.
5. Launch Spell Sword from the LiveArea.

The final directory structure must be:

```text
ux0:data/spellsword/
├── game.apk
├── libspellsword.so
├── original-assets/
├── audio-pcm/
├── files/
└── external/
```

The preparation process generates 199 game files.
Approximately 130 MiB of storage is required for game data.

Do not overwrite an existing installation without
backing up your save data.

## Supported APK

Version: 1.0.5
Architecture: armeabi
APK size: 18,778,121 bytes

APK SHA-256:

```text
d1b5e856d759022a434b6aea4af4b8828e2bea0cd32eabf2694b258531ce5fa0
```

ARM library SHA-256:

```text
a0ab92a9a27a6d5e8d39fcbaa03e0b87e23a9fea61d8ffa17ce863358707416c
```

Other APK versions and modified APKs are not supported.

## Menu Controls

| Button | Action |
|--------|--------|
| D-Pad | Navigate and select |
| Cross | Confirm |
| Circle | Cancel / Back |
| L / R | Switch tabs where applicable |
| Left Analog Stick | Navigation or scrolling |

Touchscreen navigation is also supported in applicable menus.

## Save Data

Game progress is stored locally on the PS Vita.

The Reset Data option is available in the Cheats menu.
This action requires confirmation and closes the game
after successful save deletion.

Back up your save before using this option.

## Diagnostic Logging

Diagnostic logging is disabled by default.

To enable logging, open Options and activate Create Logs.

Logging is automatically disabled when the game
is restarted.

## Building from Source

The project uses VitaSDK, CMake, vitaGL and additional
PS Vita homebrew libraries.

The current development build requires a specific
dependency configuration.

Complete reproducible build instructions will be
provided before the 1.0.0 release.

## Troubleshooting

### Unsupported APK

Make sure your APK matches the supported version,
architecture and SHA-256 checksum.

### Missing Game Files

Check that all generated files are located inside
ux0:data/spellsword/.

### Audio Problems

Make sure the audio-pcm directory was generated
successfully using FFmpeg.

### Performance Problems

Disable Create Logs in the Options menu.

### Reporting Issues

Include your port version, PS Vita model, firmware,
steps to reproduce the issue and relevant logs.

Do not upload your APK, proprietary game assets
or personal save data.

## Credits

- Boggy — PS Vita port and adaptation
- FireFruitForge — Original game development
- Everplay — Original game publishing
- VitaSDK contributors
- vitaGL contributors
- PS Vita homebrew community

Additional dependency credits and license notices
will be documented before the public release.

## Disclaimer

This is an unofficial fan-made port.

This project is not affiliated with Sony Interactive
Entertainment or the original game developers.

All original game assets, trademarks and intellectual
property belong to their respective owners.

No original APK, proprietary game library or original
game resources are distributed with this repository.

## License

Third-party source files retain their original licenses.

The licensing of the complete port will be finalized
following a dependency and source-code license review.

