# XEGE distribution notices / 第三方组件声明

The root [LICENSE](LICENSE) is the repository's GNU LGPL 2.1 license text.
Third-party files retain their original copyright and license notices; this
document records those notices and does **not** grant or change any license.

| Component | Source files | Original notice |
| --- | --- | --- |
| CameraCapture (ccap) | `3rdparty/ccap` pinned by `source-submodules.txt` | MIT; Copyright (c) 2025 Wang Yang. [License text](licenses/ccap-MIT.txt). |
| stb_image, stb_image_write, stb_image_resize2 | `src/external/stb_*.h` | MIT or public domain; Copyright (c) 2017 Sean Barrett. [Original alternatives](licenses/stb-MIT-or-public-domain.txt). |
| sdefl, sinfl | `src/external/sdefl.h`, `sinfl.h` | MIT or public domain; Copyright (c) 2020-2023 Micha Mettke. [Original alternatives](licenses/sdefl-sinfl-MIT-or-public-domain.txt). |
| Compatibility stdint.h | `include/ege/stdint.h` | Public domain notice, contributor Danny Smith, retained in the header. |
| Historical MT19937 adaptation (removed from this candidate) | Earlier `src/random.cpp` in the public Git history | Original header names 2009 Chipset, GNU AGPL v3 or later, and original Makoto Matsumoto/Takuji Nishimura/Lyell Haynes credits. [AGPL v3 text](licenses/AGPL-3.0.txt) is retained for historical transparency, not a new license grant. |

**Historical licensing concern:** prior `src/random.cpp` stated
AGPL-3.0-or-later, whereas the repository root states LGPL-2.1. In this
candidate the old internal engine is removed and the public EGE random API
is independently implemented using the standardized C++ `std::mt19937`
engine, including a one-word historical stream adjustment after explicit
reseeding for compatibility with existing Windows applications. Prior
source history retains its original notices. This change does
not retroactively resolve prior releases or establish legal compatibility
of any other material. No existing license grant is modified. Maintainers
should review residual distribution questions before an official release.

## Sources accompanying binary archives

The candidate binary distribution contains a complete tracked-source archive
`source/xege-27.01.0-source.tar.gz` (the corresponding XEGE source tree,
build scripts, and pinned ccap source tree). See `source-commit.txt` and
`source-submodules.txt` for exact immutable commits. The source locations are
[https://github.com/x-ege/xege](https://github.com/x-ege/xege) and
[https://github.com/wysaid/CameraCapture](https://github.com/wysaid/CameraCapture).
The archive does not include repository credentials, local changes or build
caches.

Distributors/consumers should read the actual license terms, including the
conditions applicable to redistribution of static-linked applications. The
presence of source and notices in this archive is not a legal determination
that all obligations of downstream applications or combined licensing are met.
System-provided Cairo/X11, Apple frameworks, Windows SDK/CRT, and compiler
runtimes are not bundled as separate SDK files; their original upstream terms
continue to apply.
