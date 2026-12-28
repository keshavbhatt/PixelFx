# Changelog

All notable changes to libpixelfx. The format follows Keep a Changelog; the version follows
Semantic Versioning (the API may change before 1.0).

## [Unreleased]

### Changed

- About three times faster on a 24 MP photo (3.4 s to 1.1 s for load, a typical edit and a
  JPEG save on 14 threads), with a third less memory: pointwise steps read precomputed tables,
  blurs walk memory along rows and run on every core, colour conversion between matrix-shaper
  profiles is a matrix and tabulated curves (LittleCMS for the rest), loading decodes straight
  into the image and saving converts row by row into the output buffer.
- `render` takes the image by move when the caller is done with it.
- `load` refuses images over 512 megapixels with a reason, and reports running out of memory
  as an error instead of throwing.

### Fixed

- Large XMP no longer overflows the stack. Removing the location or embedded previews from it, and
  reading Lightroom presets, ran `std::regex`, which recurses for every character: a photo with a
  long run of padding or a long property crashed when it was saved with its metadata. They now
  scan the text in loops.
- `writableExtensions` lists a format only when it really encodes: libheif can be present with
  no HEVC or AV1 encoder, and those formats were offered and then failed.
- Found by fuzzing: a curve whose points meet once clamped into 0 to 1 is now dropped, not
  kept broken; setting names that are empty or contain a dot, and a value that is also the name
  of a group, are dropped with a reason. Every document PixelFx writes reads back the same.

### Added

- Spot heal: `Spot` and `Spots` (a new settings value, `ParamType::SpotList`), the `heal`
  operation that runs first, on the upright photo, so a later crop never moves a spot;
  `healSpot` (the source copied in with its tone fitted to the surroundings as a plane per
  channel, then feathered) and `findHealSource` (a nearby patch whose surroundings match and
  whose inside is clean). Recipes are at version 2 (`kRecipeVersion`) for `heal.spots`;
  version 1 recipes read unchanged.
- Batch documents are at version 2 (`kBatchVersion`, `currentVersion`): `BatchBody` carries the
  user's looks the stack refers to (`looks`, `EmbeddedLook`), a named size (`sizePreset`,
  `fitInside`) and the watermark as JSON text for the app. A look on its own is written as a
  look step; looks embedded in a step are read too. Version 1 batch files read unchanged; a
  version above 2 is refused as newer. `Look` and `Lut` compare with `==`.
- `engineVersions` names the libvips and Little CMS versions loaded at run time, for an About
  box or a bug report.
- `blendOverlay` lays an 8-bit sRGB picture with premultiplied alpha (a watermark drawn by the
  caller) over an image in linear light; `meanLuminance` of a rectangle.
- `readExif` reads the camera, lens, date taken, ISO, aperture, shutter speed and focal length
  from an Exif block, without a metadata library.

- Colour lookup tables: `parseCube` and `loadCube` read `.cube` files (1D and 3D, with their
  domain), `lutFromHald` reads a HaldCLUT picture, `applyLut` applies one with tetrahedral
  interpolation and a mix. `pfx apply --lut FILE[:MIX]`.

- Looks: `Look` and `applyLook` (registry steps and LUT steps, one strength blended in linear
  light), `RenderOptions::look` and `lookStrength`, and look documents (`.pfxlook`) in
  `parseDocument` and `serializeDocument` with their LUTs embedded. `bakeLook` flattens a look's
  colour-only steps into a 3D table and names the rest; `cubeText` writes a table as a .cube.

### Added (tooling)

- libFuzzer targets for the document parser, the image loader, the Exif reader and the `.cube`
  reader (`make fuzz`).

### Added

- Geometry: quarter turns, flips, straightening with an automatic inscribed crop, and crop by
  fractions of the image; `pfx::outputSize` gives the rendered size without rendering.
- Effects: vignette (amount, midpoint, roundness), grain (amount, size; repeatable, tied to the
  image so a preview shows the same grain) and fade.
- Colour mixer: hue, saturation and luminance for eight colour bands, blended between
  neighbouring bands and fading out toward grey.
- Colour grading in the split-toning form: a shadow colour, a highlight colour, their amounts
  and a balance; lightness is kept and pure black and white stay neutral.
- Recipes keep named snapshots (`Document::snapshots`, the body's "snapshots" of presets.md).
- `fillSize` and `fitInside`: exact sizes for size presets (crop to fill, or fit with a border).
- Batch recipes (`.pfxbatch`, docs/presets.md section 4): the stack of embedded presets, Auto
  first, keep existing edits, resize and output are read and written (`Document::batch`).
- Lightroom and Camera Raw presets (`.xmp`) read as PixelFx presets (`importXmpPreset`): light,
  white balance, colour, mixer, split toning and colour grading, curves, detail, vignette and
  grain mapped; everything else the preset changes is listed for the user.
- Saving without the location (`SaveOptions::keepLocation`, `withoutLocation`): the Exif GPS
  block is unlinked and zeroed, XMP GPS properties removed, without a metadata library.
- `neutralWhiteBalance`: the temperature and tint that make a picked colour grey.
- Perspective: vertical and horizontal keystone correction (`geometry.perspective.*`), with no
  empty corners and no change of size.
- Dehaze (dark channel prior with a guided filter, worked out on a copy about 1000 pixels
  across so a preview and the export share the same haze map); negative values add haze.

## [0.1.0] - 2026-11-04

### Added

- Float RGBA image in linear Rec.2020, colour maths (sRGB and perceptual encodings, Bradford
  adaptation, Planckian white points).
- Settings with dotted keys, the operation registry with parameter ranges and units, and
  PixelFx documents (presets and recipes) in JSON with unknown keys preserved.
- Operations: exposure, tone, white balance, vibrance and saturation, curves, clarity,
  sharpening, noise reduction.
- Loading and saving through libvips with colour management through LittleCMS.
- The `pfx` command line tool.
