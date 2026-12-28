# Third-party components

Every dependency, why it is here, and its licence. A new dependency needs an ADR in
`DOCS/DECISIONS.md` and a row here (CODING_STANDARDS section 10).

## libpixelfx (`libs/pixelfx-core`, Apache-2.0)

| Component | Version | Licence | Use | How it is obtained | ADR |
|---|---|---|---|---|---|
| libvips (with its C++ API) | 8.15 or later (8.18 in the snap) | LGPL-2.1-or-later, linked dynamically | Decoding, encoding, orientation, resizing | System package; snap part and Flatpak module at release | ADR-003 |
| LittleCMS | 2.14 or later | MIT | Colour conversion through ICC profiles | System package | ADR-003 |
| libjpeg-turbo | 2.1 or later | IJG, BSD-3-Clause and zlib, linked dynamically | Lossless JPEG optimisation through the coefficient API (Compress only) | System package; the runtimes and vcpkg have it | ADR-010 |
| zlib | 1.2.11 or later | Zlib, linked dynamically | Deflate for the PNG writer, inflate for compressed PNG text | System package; the runtimes and vcpkg have it | ADR-010 |
| Lensfun | 0.3.4 in every build | LGPL-3.0, linked dynamically; its lens database CC-BY-SA-3.0, shipped as data | Lens profiles: a lens's distortion, lateral chromatic aberration and vignetting, found from the photo's camera and lens (optional at build time) | System package; dev builds: `scripts/build-deps.sh` on Linux, vcpkg on Windows and macOS (pinned in `scripts/deps-pins.sh`, ADR-015); a snap part and a Flatpak module at release | ADR-013 |
| nlohmann/json | 3.12.0 | MIT | Reading and writing PixelFx documents (private, header-only) | System package, or fetched at a pinned SHA-256 | ADR-007 |
| doctest | 2.4.12 | MIT | Library tests only, not shipped | System package, or fetched at a pinned SHA-256 | ADR-007 |

## The app (`app/`, GPL-3.0-or-later)

| Component | Version | Licence | Use | How it is obtained | ADR |
|---|---|---|---|---|---|
| Qt | 6.11 | LGPL-3.0 (and GPL-3.0 for some tools), linked dynamically | The UI; Qt D-Bus on Linux for notifications (ADR-011) | `kde-qt6-core24-sdk` snap (dev), the KDE runtimes (packages), install-qt-action (CI) | ADR-000 |
| Qt Linguist tools (lupdate, lrelease) | 6.11 | GPL-3.0 (build tools, not shipped) | Build time only: compiles the English plural forms (`app/i18n/pixelfx_en.ts`) into the app | Part of Qt (qttools): the snap SDK, the KDE SDKs, install-qt-action, `scripts/ci/fetch-qt.py` | ADR-014 |
| Lucide icons | snapshot ba6751ac (2026-09-18) | ISC | UI glyphs in `app/src/resources/icons/ui` (notice alongside) | Pulled from the rewrite kit's vendored set | ADR-000 |
| EmulsionPresets | v3.1.4 (2026-11-04) | MIT | The built-in preset catalog in `app/src/resources/presets`: 431 of its Lightroom presets converted by the library's importer and renamed (`scripts/catalog`) | The release ZIP of github.com/peva3/EmulsionPresets, converted at development time; not fetched by the build | ADR-009 |
| libvips | 8.18.7 in every build | LGPL-2.1-or-later | As for the library; dev builds compile it against the snap SDK | `scripts/build-deps.sh` on Linux, vcpkg on Windows and macOS (pinned in `scripts/deps-pins.sh`, ADR-015) | ADR-008 |
| libheif | 1.23.7 in every build | LGPL-3.0-or-later, linked dynamically | HEIC and AVIF reading in dev libvips (no encoders, no plugin loading) | `scripts/build-deps.sh` on Linux, vcpkg on Windows, macOS and for the AppImage (pinned in `scripts/deps-pins.sh`, ADR-015) | ADR-003, ADR-008 |
| libde265 | 1.1.3 in every build | LGPL-3.0-or-later, static inside libheif | HEVC decoding for HEIC | `scripts/build-deps.sh` on Linux, vcpkg on Windows and macOS (pinned in `scripts/deps-pins.sh`, ADR-015) | ADR-003, ADR-008 |
| dav1d | 1.5.4 in every build | BSD-2-Clause, static inside libheif | AV1 decoding for AVIF | `scripts/build-deps.sh` on Linux, vcpkg on Windows and macOS (pinned in `scripts/deps-pins.sh`, ADR-015) | ADR-008 |
| libjxl | 0.12.0 in every build | BSD-3-Clause, linked dynamically | JPEG XL reading and writing in dev libvips | `scripts/build-deps.sh` on Linux, vcpkg on Windows and macOS (pinned in `scripts/deps-pins.sh`, ADR-015) | ADR-003, ADR-008 |
| highway | 1.4.0 in every build | Apache-2.0 or BSD-3-Clause, static inside libjxl | SIMD for libjxl | `scripts/build-deps.sh` on Linux, vcpkg on Windows and macOS (pinned in `scripts/deps-pins.sh`, ADR-015) | ADR-008 |
| brotli | 1.1.0 (the SDK's) | MIT, linked dynamically | Compressed boxes in libjxl | `kde-qt6-core24-sdk` and `kf6-core24` snaps | ADR-008 |
| libpng | Ubuntu 24.04's, in every build | libpng-2.0, linked dynamically | PNG through libvips | The `kde-qt6-core24-sdk` and `kf6-core24` snaps on Linux, vcpkg at the same version on Windows and macOS | ADR-015 |
| libtiff | Ubuntu 24.04's, in every build | libtiff, linked dynamically | TIFF through libvips | The `kde-qt6-core24-sdk` and `kf6-core24` snaps on Linux, vcpkg at the same version on Windows and macOS | ADR-015 |
| libwebp | Ubuntu 24.04's, in every build | BSD-3-Clause, linked dynamically | WebP through libvips | The `kde-qt6-core24-sdk` and `kf6-core24` snaps on Linux, vcpkg at the same version on Windows and macOS | ADR-015 |
| libexif | Ubuntu 24.04's, in every build | LGPL-2.1-or-later, linked dynamically | Exif metadata through libvips | The `kde-qt6-core24-sdk` and `kf6-core24` snaps on Linux, vcpkg at the same version on Windows and macOS | ADR-015 |
| LibRaw | 0.22.3 in every build | LGPL-2.1-only or CDDL-1.0, on Linux static inside libvips with its symbols hidden (KDE's picture plugins bring another LibRaw), linked dynamically elsewhere | Camera RAW reading in dev libvips | `scripts/build-deps.sh` on Linux, vcpkg on Windows and macOS (pinned in `scripts/deps-pins.sh`, ADR-015) | ADR-003, ADR-008 |
| KtechpitApps | 1.1.1 | MIT (the owner's) | More apps from Ktechpit: the cards in About and the full list (`app/src/modules/KtechpitApps`); its catalog and icons from ktechpit.com, a copy built in | `git subtree` of github.com/keshavbhatt/ktechpit-apps, squashed | ADR-017 |
| Microsoft Visual C++ runtime | The one of the CI build's Visual Studio (14.x) | Microsoft Visual C++ Redistributable terms (redistributable files; no notice required) | The C++ runtime of the Windows build, inside its MSIX | Copied from Visual Studio's `VCToolsRedistDir` by `scripts/ci/package-windows.ps1` | ADR-018 |

## Mocks (`DOCS/mocks`, not shipped)

| Component | Version | Licence | Use |
|---|---|---|---|
| Lucide icons | snapshot ba6751ac (2026-09-18), from the rewrite kit | ISC | Glyphs in the HTML mocks |
