# Relinking
Download the relink and vitaGL source ZIPs from the release. Use the SDK environment described in BUILD.md. Extract both into a working directory. Build vitaGL with `make -j2 SOFTFP_ABI=0 NO_SPLASHSCREEN=1` in its source root, or supply a compatible modified archive.

```sh
cd Spell-Sword-1.0.0-Relink
bash relink.sh /absolute/path/to/libvitaGL.a
```
Output: `output/spellsword_elf`. With the original library and release SDK the output was byte-identical to the original ELF, SHA-256 `5d9cc15987dff4687d7f1f12d51f9a31d8e1fb213c28954fd1c5ba72660fbc70`.

To package a modified executable, use VitaSDK tools (proposed commands, not independently tested):
```sh
vita-elf-create output/spellsword_elf output/spellsword.velf
vita-make-fself -s output/spellsword.velf output/eboot.bin
```
In a temporary copy of the official VPK replace only `eboot.bin` with the generated file at the archive root. Back up saves and the original VPK before installing the modified package with VitaShell. The original game data is still required. Modification and reverse engineering for debugging modifications to LGPL components are not restricted by the port license.

A modified-library runtime test and the packaging procedure remain to be validated before publication.
