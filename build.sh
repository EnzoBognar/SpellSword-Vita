#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
export VITASDK="${VITASDK:-$HOME/vitasdk}"
export PATH="$VITASDK/bin:$PATH"
echo 'a0ab92a9a27a6d5e8d39fcbaa03e0b87e23a9fea61d8ffa17ce863358707416c  '"$HOME/SpellSword-Vita/preview/vita-data/spellsword/libspellsword.so" | sha256sum -c -
VGL="$HOME/SpellSword-Vita/tools/soloader-boilerplate/lib/vitagl"
test "$(git -C "$VGL" rev-parse HEAD)" = 9c23758ff17893db63887f95e9a4d9350c986d88
# Rebuild only vitaGL objects, without installing or replacing SDK libraries.
find "$VGL/source" -name '*.o' -delete
rm -f "$VGL/libvitaGL.a"
make -C "$VGL" -j2 SOFTFP_ABI=0 NO_SPLASHSCREEN=1
cmake -S . -B build
cmake --build build -j2

# Record available SDK symbols for the next compatibility decision.
{
  arm-vita-eabi-gcc --version
  for lib in "$(arm-vita-eabi-gcc -print-libgcc-file-name)" "$(arm-vita-eabi-gcc -print-file-name=libc.a)"; do
    echo "ARCHIVE $lib"
    if test -f "$lib"; then
      arm-vita-eabi-nm -g --defined-only "$lib" | grep -E ' (_Unwind_.*|__gnu_Unwind_Find_exidx|__gnu_unwind_frame|setjmp|longjmp|__exidx_start|__exidx_end)$' || true
    else echo 'archive not found'; fi
  done
} > build/runtime-symbols.txt 2>&1

arm-vita-eabi-nm -an build/spellsword_elf | grep -E "(_Unwind_|__gnu_Unwind_Find_exidx|__exidx_start|__exidx_end)" > build/unwind-linked.txt || true

# Verify the actual VPK contains every LiveArea resource.
python3 - <<'PY'
from zipfile import ZipFile
from pathlib import Path
with ZipFile('build/Spell-Sword-1.0.0.vpk') as z:
    for name in ('sce_sys/icon0.png', 'sce_sys/livearea/contents/bg0.png', 'sce_sys/livearea/contents/startup.png', 'sce_sys/livearea/contents/template.xml'):
        assert z.namelist().count(name) == 1, 'Missing or duplicate VPK entry: ' + name
        assert z.read(name) == Path(name).read_bytes(), 'VPK resource mismatch: ' + name
        print('VPK verified:', name)
PY
