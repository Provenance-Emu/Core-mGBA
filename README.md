# Core-mGBA

Static mGBA engine for Apple platforms, built for
[Provenance](https://provenance-emu.com). It plays Game Boy Advance, Game Boy and
Game Boy Color games.

## Release build

- `mgba/`: the engine, a submodule of Provenance-Emu/mgba (branch
  `Provenance-master`), pinned in `engine.json` `revision` to the commit Provenance builds.
- `provenance/version.c`: replaces mGBA's CMake-generated `version.c`. Keep it in step
  with the submodule commit.
- `engine.json`: the source list and defines from Provenance's `Cores/mGBA/Package.swift`
  (`MINIMAL_CORE`, `DISABLE_THREADING`, VFS on, no zip/PNG/sqlite). Code that includes
  the headers must define the same macros so mGBA's structs have the same layout.
- `smoke/main.c`: boots a generated Game Boy program and checks video, audio and save states.
- `.github/workflows/package.yml`: builds and checks the `libmGBA` XCFramework on every
  push and pull request, and releases it. See
  [scripts/core](https://github.com/Provenance-Emu/.github/tree/main/scripts/core).

Headers install as `mgba/...` and `mgba-util/...`, as in mGBA's own `include/` tree.

The files below this section are the older OpenEmu-era layout and aren't used by the
release build.

# mGBA-Core
OpenEmu Core plugin with mGBA to support GBA emulation
