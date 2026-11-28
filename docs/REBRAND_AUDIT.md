# PHISIKS → OGEN rebrand audit

OGEN (Open Geometry Engine) is the new name of PHISIKS from 1.1.0. This file records how the
rename was done and every PHISIKS reference that remains in the repository on purpose.

## Method

- Every occurrence was inspected; there was no blind global replace.
- Third-party code (`vendor/`, OCCT, PhysX, EnTT, Dear ImGui, Lua, glm, nlohmann) is untouched,
  including its own branding.
- Git history is preserved: the rename is ordinary commits on top of 1.1.0, with no rewritten
  history and no force-push.
- Compatibility is kept for code, build scripts and data written for PHISIKS (see the README,
  "Renamed from PHISIKS"), and is covered by tests (`tests/unit/RenameCompatTests.cpp`, the SDK
  consumer test that builds a PHISIKS-named project).

## What was renamed

| Area | Before | After |
|---|---|---|
| Product, window titles, About, docs | PHISIKS | OGEN — Open Geometry Engine |
| C++ namespace | `Phisiks::` | `Ogen::` |
| Public headers | `include/Phisiks/...` | `include/Ogen/...` |
| Libraries / CMake targets | `Phisiks*`, `Phisiks::*` | `Ogen*`, `Ogen::*` |
| CMake package | `find_package(PHISIKS)` | `find_package(OGEN)` |
| CMake options and environment variables | `PHISIKS_*` | `OGEN_*` |
| Executables | `PhisiksLab`, … | `Ogen` (editor), `OgenSamples`, `OgenRuntimeTests`, `OgenUnitTests` |
| File format ids | `phisiks-scene` / `phisiks-cad` / `phisiks-asset`, `.phcad`, `phisiks.project` | `ogen-scene` / `ogen-cad` / `ogen-asset`, `.ogcad`, `ogen.project` |
| PAI protocol id | `phisiks-pai` | `ogen-pai` |
| User data folder | `PHISIKS` | `OGEN` |
| CAD export format | `phcad` | `ogcad` |

The `phcad` export button was missed in the first pass and fixed later (commit 7681097).

## Remaining references, by category

All of these are intentional.

### 1. Backward compatibility (code)

These files exist so that older work keeps working:

- `engine/include/Ogen/PhisiksCompat.h`: `namespace Phisiks = Ogen`, and the `PHISIKS_VERSION_*`
  macros.
- `CMakeLists.txt`:
  - `-DPHISIKS_<option>` is mapped to `OGEN_<option>` with a deprecation message.
  - The generated `Phisiks/<header>` forwarding headers are installed.
  - The `phisiks-config.cmake` package is installed.
  - The `PHISIKS_LOCAL_INSTALL` environment variable is honoured.
- `cmake/phisiks-compat-config.cmake.in`: `find_package(PHISIKS)` creates `Phisiks::Core`, `Cad`,
  `Editor` and `PAI` as aliases of the `Ogen::` targets, plus `phisiks_copy_runtime`.
- Readers of files written before 1.1:
  - `SceneSerializer.cpp` reads `phisiks-scene` and `phisiks-cad`.
  - `cad/Document.cpp` reads `phisiks-cad`.
  - `AssetDatabase.cpp` reads `phisiks-asset` and `.phcad`.
  - `EditorAssets.cpp` reads the `phisiks.project` marker.
- Environment variable fallbacks: `PHISIKS_UI_SCALE`, `PHISIKS_SHADER_CACHE_DIR`,
  `PHISIKS_CPU_COMPUTE`, `PHISIKS_WINDOW_SIZE` and `PHISIKS_DEMO` are read when the `OGEN_` name
  is not set.
- The CAD export and the PAI `cad.export` method accept `"phcad"` as the old name of `"ogcad"`.

### 2. Tests of that compatibility

- `tests/unit/RenameCompatTests.cpp`
- `tools/test_sdk_consumer.cmake`, which builds a consumer project with `find_package(PHISIKS)` and
  `Phisiks::Core` / `Phisiks::Cad`.

### 3. Documentation of the rename and history

- `README.md` ("Renamed from PHISIKS" table).
- `RELEASE_NOTES.md`.
- The editor's About dialog ("Called PHISIKS before 1.1.0.").
- `docs/CLEAN_ROOM.md` and `docs/ARCHITECTURE_DECISIONS.md`. These are historical records written
  under the old name; each carries a note about the product name, and the records themselves are
  not rewritten.
- This file.

### 4. Binary test asset

`assets/models/walker.glb` holds the glTF `asset.generator` string "Phisiks assetgen", written when
the file was generated. The unit tests check this exact file, and regenerating it would change a
reference asset for a cosmetic string. It is left as is.

### 5. Outside the source tree

- The GitHub repository is still named after PHISIKS, as decided. GitHub serves it as
  `seekumuran/OGEN`, and the old URL redirects.
- The local working folder is named `Phisiks`.
- Old packages in `dist/` (ignored by git) predate the rename.

## Verification

All of the following were run on Windows (Intel UHD, VS 18 preview toolchain) at 7681097:

- Unit tests: 177 of 177 pass (run from the repository root).
- Runtime tests: 237 of 237 pass on GL 4.6 and 224 of 224 on GL 4.1. One earlier GL 4.6 run had 41
  steps time out on frame count (frames ran far faster than usual). A rerun of the same build
  passed, and so did the 1.1.0 rename commit under the same conditions.
- All other ctest suites pass: Layering (includes the brand check), DeterministicReplay, the four
  Showcase programs, PaiProtocol, and SdkConsumer (which builds under both the OGEN and the
  PHISIKS names).
- The editor launches with the title "OGEN - Open Geometry Engine".

Windows, Linux and macOS CI has not run on this branch: it has not been pushed.
