# Third-party notices
The combined port is distributed under GPL-3.0-only. The independent data preparation tool remains MIT licensed. Previously granted MIT permissions and upstream notices are preserved. Preserve source/LICENSE and all source headers. Artwork is not covered by the code license.

| Component | Revision | License |
|---|---|---|
| soloader-boilerplate | 0a382f0ebce348c8cdc68f32fb5fa3186baddc38 | MIT |
| falso_jni | 083d5a07e025c6dfbb54ac68fd1acf696c23a86c | MIT |
| falso_ndk | 7dceb3bb34de5c71a3c5b98ed30c57a0eb53c73a | Apache-2.0 |
| so_util | c4732373e33d808cd885dec3c2c75302cc4c739b | MIT |
| vitaGL | 9c23758ff17893db63887f95e9a4d9350c986d88 | LGPL-3.0-or-later |
| source/elf.h | retained header | LGPL-2.1-or-later |

License texts from the audited checkout are in `licenses/`. Upstream loader: https://github.com/v-atamanenko/soloader-boilerplate ; vitaGL: https://github.com/Rinnegatamante/vitaGL . The release provides vitaGL source and application objects for relinking; see RELINK.md. Other SDK-linked libraries and embedded third-party code require final notice/source review before public distribution. This document does not assert completed compliance.

## Additional dependency sources

The release includes a supplementary dependency source
archive containing upstream sources, build recipes,
patches and available license notices.

Third-party components retain their original licenses.

External kubridge dependency:
https://github.com/bythos14/kubridge

The original game APK, shared library and extracted
game data are not included or distributed with this port. Users must provide their own legally obtained game files. Original game content retains its respective copyrights.
