# Build (Linux release environment)
The original build script is preserved. A fresh SDK installation has not been independently validated. Tested compiler: arm-vita-eabi GCC 15.2.0. Requires VitaSDK, CMake >=3.16, make, Python 3, Git, and SDK libraries listed in CMakeLists.txt (including vitashark, SceShaccCgExt, taihen, mathneon and kubridge).

```sh
mkdir -p "$HOME/SpellSword-Vita/tools"
git clone https://github.com/v-atamanenko/soloader-boilerplate.git "$HOME/SpellSword-Vita/tools/soloader-boilerplate"
cd "$HOME/SpellSword-Vita/tools/soloader-boilerplate"
git checkout 0a382f0ebce348c8cdc68f32fb5fa3186baddc38
git submodule update --init --recursive
git -C lib/vitagl checkout 9c23758ff17893db63887f95e9a4d9350c986d88
```
Use a fresh dependency checkout: build.sh deletes vitaGL object files and its archive before rebuilding. Prepare the game data with the tool and place the generated directory at `$HOME/SpellSword-Vita/preview/vita-data/spellsword`. The script checks the original library SHA-256 (`a0ab92a9a27a6d5e8d39fcbaa03e0b87e23a9fea61d8ffa17ce863358707416c`).

From the port repository root, with the required SDK libraries installed:
```sh
export VITASDK="$HOME/vitasdk"
export PATH="$VITASDK/bin:$PATH"
bash build.sh
```
Output: `build/Spell-Sword-1.0.0.vpk`. vitaGL is built with `SOFTFP_ABI=0 NO_SPLASHSCREEN=1`. Title ID SPELL0110, APP_VER 01.00. See RELINK.md for the separately verified link step.

## Official v1.0.0 build environment

| Component | Version |
|---|---|
| VitaSDK | 2026.08 |
| vitasdk-core | 2026.08.1-1 |
| ARM GCC | 15.2.0 |
| VDPM | 0.1.3-1 |
| SDK sequence | 20261215125 |
| vitaShaRK | 1.7-1 |
| SceShaccCgExt | 1.0.1-2 |
| libmathneon | 0.0.0.r11.g0faab81-1 |
| taihen | 0.11-1 |
| kubridge | 0.0.0.r19.g417ddde-1 |
| zlib | 1.4-1 |

The official build uses vitaGL commit
9c23758ff17893db63887f95e9a4d9350c986d88,
not the globally installed VitaSDK version.
