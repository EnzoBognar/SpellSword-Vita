# Spell Sword — PS Vita
[Português brasileiro](README.pt-BR.md)

Unofficial PS Vita port of Spell Sword by Boggy. Version 1.0.0 has passed clean-install and console smoke testing.

## Quick installation (recommended)

1. Download `Spell-Sword-1.0.0.vpk` and `spellsword.zip` from the [latest release](https://github.com/EnzoBognar/SpellSword-Vita/releases/tag/v1.0.0).
2. Extract the ZIP and copy the `spellsword` folder to `ux0:data/`.
3. Install the VPK using VitaShell.
4. Launch Spell Sword from the LiveArea.

Spell Sword is no longer commercially available, according to the port maintainer. Python, FFmpeg and a separate APK are not required for this installation method.

Back up existing saves before updating.

## Requirements for manual data preparation
Homebrew-enabled PS Vita, VitaShell, a legally obtained original Spell Sword 1.0.5 armeabi APK, Python 3.8+ and FFmpeg on PATH.

## Alternative installation (manual data preparation)
1. Download the VPK and SpellSword-Data-Tools.zip from the [v1.0.0 release](https://github.com/EnzoBognar/SpellSword-Vita/releases/tag/v1.0.0).
2. Extract the tool and place your APK in the same directory. Alternatively use the repository's `tools/` directory.
3. Install Python and FFmpeg (Windows: `winget install Python.Python.3.12` and `winget install Gyan.FFmpeg`; Ubuntu/Debian: `sudo apt install python3 ffmpeg`; macOS: `brew install python ffmpeg`). Open a terminal in that directory.
4. Run the following command (on Windows replace `python3` with `py -3`).

```sh
python3 prepare_spellsword.py "Spell_Sword_v1.0.5_armeabi.apk"
```
5. Copy the generated `spellsword` directory to `ux0:data/` and install the VPK with VitaShell. Back up existing saves before updating; do not overwrite them.

The tool prepares 199 game files, approximately 130 MiB. Windows and macOS have not been validated in the release environment.

## Controls and features
D-pad and left stick for navigation, Cross to confirm, Circle to go back, L/R for tabs, touch on supported screens. Missions, Endless, shop, audio, saves and cheats. Create Logs defaults to off at every launch. Reset Data in Cheats deletes the save after confirmation. Button remapping is not supported.

## License and credits
The port is licensed under GPL-3.0-only. The independent data preparation tool remains MIT licensed; third-party components retain their licenses. Artwork distribution is authorized according to the maintainer. The original game content is not covered by the port's GPL license and retains its respective copyrights. Not affiliated with Sony or the original game creators.

## APK SHA-256
`d1b5e856d759022a434b6aea4af4b8828e2bea0cd32eabf2694b258531ce5fa0`

## Data layout
```
ux0:data/spellsword/
  game.apk
  libspellsword.so
  original-assets/
  audio-pcm/
  files/
  external/
```

[BUILD](BUILD.md) · [RELINK](RELINK.md) · [CREDITS](CREDITS.md) · [Third-party notices](THIRD_PARTY_NOTICES.md) · [License](LICENSE) · [Changelog](CHANGELOG.md)

## Original game compatibility

| Property | Expected value |
|---|---|
| Android version | Spell Sword 1.0.5 |
| Architecture | armeabi |
| APK size | 18,778,121 bytes |
| libspellsword.so SHA-256 | `a0ab92a9a27a6d5e8d39fcbaa03e0b87e23a9fea61d8ffa17ce863358707416c` |

## Download integrity

On Linux, download the release files and SHA256SUMS.txt
into the same directory and run:

    sha256sum -c SHA256SUMS.txt

The vitaGL source and Relink packages are intended for
developers and are not required to play the game.
