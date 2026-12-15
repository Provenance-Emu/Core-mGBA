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
  (`MINIMAL_CORE`, `DISABLE_THREADING`, VFS on, no zip/PNG/sqlite).
- `provenance/flags.h`: those defines, installed as `mgba/flags.h`. The installed
  `mgba-util/common.h` includes it first, so code that imports the module or includes any
  header gets the same struct layout as the library without passing the macros. A
  different value for one of them is a compile error. Keep it in step with `engine.json`.
- `smoke/main.c`: boots generated Game Boy and Game Boy Advance programs, built without
  the macros as a consumer is, and checks video, audio, memory and save states.
- `.github/workflows/package.yml`: builds and checks the `libmGBA` XCFramework on pushes to
  `Provenance/spm` and on pull requests. Releases are cut by hand for now (run it with a
  version): the repository has old tags up to v0.8.4 without releases, so an automatic
  release would take v0.8.5. Once v0.9.0 is out, merges can release patches automatically
  again by putting `github.event_name == 'push' ||` back into the `release` job's condition. See
  [scripts/core](https://github.com/Provenance-Emu/.github/tree/main/scripts/core).

Headers install as `mgba/...` and `mgba-util/...`, as in mGBA's own `include/` tree.

The files below this section are the older OpenEmu-era layout and aren't used by the
release build.

# mGBA-Core
OpenEmu Core plugin with mGBA to support GBA emulation
