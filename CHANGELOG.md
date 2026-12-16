# Changelog

Versions are per-repo; each release is a tag with a GitHub Release, and from
v1.5.3 on the per-OS zips are attached to it (earlier zips went to a private
download share). Ports can sit on different versions — see [PORTS.md](PORTS.md).

## v1.5.15 — 2026-12-17 (Windows, macOS)

On Windows the update check can now fetch and install a release by itself, and on both systems the settings
overlay counts its "need a restart" changes correctly. Nothing changes in the game itself or in either renderer.

- **The settings overlay (F4) no longer opens with "N change(s) need a restart" when nothing was changed.** Settings
  read from `futari.ini` and the command line while the program starts were counted as changes. A setting now
  counts when its value differs from the one the program started with, and stops counting when it is put back.
  The same SDK change as in daytona_recomp, where it was checked; here it was built and not looked at.
- **Steam Deck / Linux builds: Steam's on-screen keyboard no longer opens over the game.** Started from Steam on a
  Steam Deck, the game came up with Steam's keyboard over the lower half of the screen. The SDK's SDL window
  turned text input on once, when it opened, and left it on; under Steam on a Deck (`SteamDeck=1`) SDL answers
  that by asking Steam for its keyboard. Text input is now on only while a text box of the overlay is active.
  The same two SDK changes as in daytona_recomp v1.2.1. Checked on a Steam Deck in Gaming Mode with a Linux build
  of v1.5.14 (Renut renderer) started through Steam: title screen with no keyboard. This repository ships no
  Linux build. The Windows and macOS builds of this release start with the change in (the release's boot checks);
  typing into a text box of the overlay was not tried here (in daytona_recomp the same change was run on Windows
  and macOS, and typing works as before).
- **Linux builds quit when the system asks them to.** SDL turns SIGTERM and SIGINT into a quit event, and the
  SDK's SDL event loop dropped it, so `kill`, Ctrl+C in a terminal and Steam closing the game were all ignored.
  The request is now handled as the window's close button. Checked on the same Deck build: the game is gone about
  0.2 s after the request; before, it had to be killed.
- **Windows: "Check for updates" can now download and install the release.** When a newer release is found, the
  Settings page offers "Download and install": it downloads the Windows zip and its `.sha256` from the release,
  checks the SHA-256, and replaces the program files next to `futari.exe` (the exe, its DLLs, the scripts and text
  files). Files in use are moved aside as `<name>.old` and removed at the next start; if any file cannot be
  replaced, everything goes back and nothing is changed. `futari.ini`, the game files and the saved games are not
  touched. "Restart now" starts the new version. Still never automatic: nothing is asked of the network unless the
  button is pressed. `futari.exe --futari_update` opens the Settings page and checks at once. After an update the
  Renut shaders need redoing as before (F2, "Redo the shaders").
- The code is `src/update/self_update.*`, shared with the sibling ports (it names no game). macOS keeps the plain
  check and "Open the release page" (`src/launcher/update_check.*`), unchanged.
- Tested on Windows against a local server only (check, 107 MB download, install with the DLLs loaded, restart,
  clean-up). Not tested: a download from GitHub itself, the buttons with a pad or the keyboard (the mouse was
  used), an update started from the F2 screen over a running game.

## v1.5.14 — 2026-11-29 (Windows, macOS)

Two fixes in the runtime underneath the game, found in the sibling Daytona
port. Neither has been seen to go wrong in this port; they are here so that it
cannot. Nothing changes in the game itself or in either renderer.

- **A rare crash a few seconds into start-up is closed off.** A new game
  thread and the thread that created it could both set its name at the same
  moment, and one freed a string the other had already freed. Daytona's macOS
  build died that way in about one start in ten. This port runs the same code;
  v1.5.13 started 30 times out of 30 on macOS, so it has not been seen here.
- **macOS and Linux: the game's memory is no longer left behind after it
  closes.** Every run left its shared memory object registered with the system
  until the next restart, because the clean-up ran in a teardown that the exit
  path skips. The name is now removed as soon as the memory is created. On
  Linux those objects are files under `/dev/shm` that fill it after a few
  dozen runs; Linux builds of this port come from
  [futari-linux](https://github.com/cerroverb/futari-linux), which needs the
  same change.
- **Windows: the binaries no longer record where they were built.** The
  v1.5.11 entry below says the Windows build never carried the build machine's
  source paths. It did: every public Windows zip up to v1.5.13 has the
  builder's user folder in `futari.exe`, `rexruntime.dll`, `rexgpu-xenos.dll`
  and the eight game-mode DLLs (180 strings in v1.5.13). `CMakeLists.txt` now
  passes the path map to clang-cl as well (through `/clang:`, since clang-cl
  ignores the bare flag), and `scripts/stage_win_zip.sh` refuses a stage whose
  binaries still record a user folder. The v1.5.13 Windows zip was replaced
  with such a build on 27 November; this is the first tagged release built
  that way. Nothing changes in how the game runs.
- `tests/screen_layout_test.cpp` compiles under `-Werror` with GCC 13 as well.

## v1.5.13 — 2026-11-23 (Windows, macOS)

Fixes from a read-through of the port's own code, before handing it on
([#11](https://github.com/springah/futari_recomp/issues/11)). Nothing changes
in the game itself or in either renderer.

- **A damaged disc image no longer ends the program during setup.** The
  directory walk had no limits: a table that lists itself as its own
  subdirectory recursed until the stack was gone, and a size field of
  0xFFFFFFFF asked for 4 GiB. Tables are now capped at 16 MiB and 32 levels,
  one that is listed twice is refused, and nothing leaves the setup's worker
  thread as an exception. Entry names Windows would not store as the file they
  name (NUL, CON, a trailing dot, `?`, `*` and the like) are refused as unsafe.
  `extract_iso.py` has the same limits and the same name check.
- **An extraction that did not finish is asked for again.** A cancelled or
  failed extraction left `default.xex` behind, and every later start took that
  for an installed game. The extractor now puts a marker file,
  `futari_extract_incomplete`, into `assets/` before the first game file and
  removes it only when everything came out whole; while it is there the setup
  screen comes back and says why. `extract_iso.py` keeps the same marker.
- **A full disk cannot cut `futari.ini` short.** Both places that write it
  (the F4 / title save and the F2 settings screen) replaced the file with
  their temporary copy without checking that the copy had been written.
- **A failed shader dump ends with exit code 2.** `--futari_renut_dump_shaders`
  set the code and never used it; the process always ended with 0.
- **`stage_win_zip.sh`** finds a Python that runs (`python3`, `python`,
  `py -3`, or `PYTHON=`), refuses a version that is not the tree's and the
  exe's, and refuses a build-tree `futari.ini` with a path of the machine or a
  renderer line in it.
- **The commit identity check** in CI accepts any GitHub noreply address and
  runs on the project's own repository whoever owns it, so a second
  maintainer can push here.
- **numpy** is named where it is needed (README, RUN.txt, `make_shaders.py`),
  `build.ps1` installs it with xxhash, and the early-alpha pass says so when
  it is missing instead of silently changing nothing. `extract_iso.py` no
  longer needs Python 3.9.

## v1.5.12 — 2026-11-20 (Windows, macOS)

The Renut work in this release is Decidetto's
([#10](https://github.com/springah/futari_recomp/pull/10)): the frame at the
window's size, live resize, the layouts, the zoom multiplier and Sharp
smoothing. The entries on where Sharp is stored, the resized window, the
`[Display] resolution` unit, `resolution_scale` and macOS high pixel density
came out of its review.

- **Renut draws the game at the window's own size.** With Renut the game's
  frame used to come from its 3-entry video-mode table (1280x720, 1920x1080 or
  1920x960) and was scaled to the window afterwards. A new value of
  `renut_resolution`, `output`, now the default, gives the game the window's
  size instead, at any aspect, portrait included: two guest post-patches
  replace the mode table's result and the game's screen-size floats. Renut
  renders that frame at scale 1 and presents it 1:1 (point sampled, no second
  resample), so the game's own gameplay blit is the only resample left. Frames
  larger than the 10 MiB EDRAM (above about 1920x1200) used to fail Renut's
  `CreateSurface`; such a surface now gets no EDRAM reservation, since host
  targets never live there. The fixed presets (`720p`, `1080p`, …) behave as
  before. No translated game shader changes, so existing `vulkan_spirv.bin`
  packages keep working.
- **Live resize, fullscreen and resolution switches without a restart.**
  Dragging the window, F11, minimise and restore resize the guest's automatic
  back and front buffers in place at a frame boundary, and switching between
  `output` and a preset applies at once. Sizes are physical pixels, whatever
  the Windows scaling.
- **`[Display] resolution` is now a size in physical pixels, on both
  renderers.** It used to be scaled by the Windows display scaling: at 150 % a
  `resolution = 1920x1080` line opened a window 2880x1620 pixels large, and it
  now opens one of exactly 1920x1080 pixels. At 100 % scaling nothing changes.
  This is the one change here that default-renderer players see: if the window
  is smaller than it was after updating, raise the line (or pick a size on F2).
- **Layouts at aspect ratios other than 16:9 (Renut, `output`).** The
  wallpaper and the title picture cover the frame, menus stay readable when
  the window is narrow, full-screen pictures fill the frame, and the title's
  exit hint keeps to its corner.
- **The gameplay zoom shows its multiplier.** Screen > Layout Setting's zoom
  showed a raw number (80 for 3x); under `output` it shows `3.00x`, with the
  game's `DbD` mark at whole multipliers, and the label drops its own
  parenthesised copy. The limit rises with the window size, so the largest
  whole multiplier that fits is always reachable (6x at 3840x2160), and a new
  save starts at that multiplier. The stored value is unchanged, so old saves
  keep their zoom.
- **Sharp bilinear Smoothing.** Picture Setting > Smoothing now reads Smooth /
  Sharp / Off. Sharp keeps the art's pixels crisp at non-integer zooms (nearest
  at the largest whole factor, bilinear for the rest) and is exactly Off at
  whole zooms. On Renut, Smooth draws with float bilinear weights. The default
  renderer draws Sharp as Smooth. At odd window sizes the gameplay quad is
  moved onto whole pixels, so Sharp and Off land on the same pixel grid.
  Sharp is this port's own, so it is not written into the game save: the save
  keeps the game's On, and `futari_sharp_smoothing` in `futari.ini` (written
  the moment the menu changes it) says that On draws Sharp. A save therefore
  stays safe to open in v1.5.11 and older, futari-linux and futari-nx, whose
  two-label Smoothing list cannot show a third value. The setting is one for
  all eight Picture presets, and it is off until you pick Sharp.
- **A window you resized keeps its size.** Drag the window to a new size and
  save (F4 "Save to config", or F2): `[Display] resolution` gets the window's
  size, and F2's "current (W x H)" shows it. A size picked on F2 since the
  start still wins. It matters more now that Renut's frame is the window.
- **Fix: Options > Screen no longer crashes Renut.** The page's frame overlay
  draws through `D3DDevice_BeginIndexedVertices`, which Renut did not hook; the
  game's own state flush then read Renut's shader record as a guest shader and
  bugchecked (0xF5). The function is now hooked through the existing
  `BeginVertices` path, and `Reset`, `BlockUntilIdle` and the texture-level
  hooks are mapped as well.
- The F4 overlay no longer lists the window and frame size settings
  (`renut_resolution`, `resolution`, the window size); `[Display]` and the
  game's own menu own them. The default renderer's `resolution_scale` stays
  listed, since nothing else exposes it. Reset all keeps the renderer choice.
- **macOS, Renut: `--sdl_high_pixel_density=true` works.** With that option
  (off by default, as before) the window's Metal layer is 2x, but the
  swapchain was sized in points, so every present was answered as a mismatch
  and the swapchain was rebuilt every frame (about 60 times a second, in
  v1.5.11 and earlier too). The swapchain now takes its size from the layer
  itself: the game draws at the display's own pixels (a 3600x2072 frame in an
  1800x1036-point window on a 14-inch MacBook Pro) and the swapchain is made
  once. Without the option nothing changes. The full-pixel frame costs GPU
  time: the mode menu ran at about 43 fps here against 56 without the option.
- For builders: twelve more std-only unit tests under `tests/`, each a job in
  the Guards workflow, and dev aids that do nothing unless set: frame captures
  (`--futari_renut_capture_path`, F9, now with the 1x gameplay source image),
  input record and replay with window events (`--futari_dev_input_record`,
  `--futari_dev_input_replay`) and forced settings for test runs
  (`--futari_dev_frame_size`, `--futari_dev_zoom`, `--futari_dev_smoothing`).

## v1.5.11 — 2026-11-20 (Windows, macOS)

- **A failed game load no longer hangs on the way out.** v1.5.10 stopped the
  crash after the error box, but about one time in ten the process then stayed
  behind as a window that had stopped responding: the SDK's shutdown
  force-ended its audio thread, and when that thread happened to hold a lock
  the shutdown waited on it forever. A failed load now ends the process
  directly, as closing the window already does. Checked on Windows with 38
  failed loads in a row (v1.5.10: 1 hang in 16). Same fix as in the Zuma and
  Daytona ports.

- **macOS: the app no longer records where it was built.** The executable, the
  runtime, the eight game-mode libraries and the bundled DirectX Shader
  Compiler carried the full source paths of the build machine (the compiler
  writes them for log and assertion messages), and the libraries also carried
  that machine's library directory as a run-path. Source paths now read
  `./src/...` and the libraries look beside themselves. The Windows build never
  had them (wrong, as it turned out: see the entry after v1.5.13). Nothing changes in how the game runs.

## v1.5.10 — 2026-11-20 (Windows, macOS)

- **No more crash after a failed game load.** When the game's executable
  cannot be loaded (a damaged or incomplete `default.xex`), the error box was
  followed by a crash with heap corruption (0xC0000374): on that exit the SDK
  destroyed the window before the input drivers that still pointed at it. The
  process now exits cleanly. The same change makes the process exit at once if
  the game ever ends by itself, as it already did when the window is closed.
  Same fix as in the Zuma and Daytona ports.

- **F4 overlay: the VSync box now means what the F2 one means.** The SDK's box
  showed the game's own `vsync` setting and changed both that and the window's.
  With `present_vsync` off by default it read ticked while the window presented
  at once, and unticking it took the game off its 60 Hz clock. It now reads and
  sets `present_vsync` alone; `vsync` stays in the cvar list.

- Launcher settings page: a developer build that has the shaders built in no
  longer says "not prepared yet (Renut would draw nothing)"; it says they are
  built in. Public builds read as before.

## v1.5.9 — 2026-11-15 (Windows, macOS)

- **Windows, default renderer: VSync on no longer slows the game (#8).** With
  the F2 VSync box ticked (`present_vsync = true`) the window used to wait for
  the display's refresh inside every present (`Present(1)`). That wait was
  measured costing the game 1 to 2 of its 60 frames a second on a 59.94 Hz
  panel (2026-11-07, the reason v1.5.7 turned the box off by default), and a
  player on a Ryzen 4750GE's integrated Radeon reported the game plainly slow
  with VSync on and right with it off. VSync on now presents each frame at
  once with tearing disallowed: the display takes the newest finished frame at
  each refresh and nothing waits, so the game keeps its own 60 Hz pace on any
  panel, and fullscreen still does not tear. It is the same present call as
  VSync off minus the tearing permission, which is the call the 11-07 census
  read at 60.00. The old waiting path stays for comparison as
  `present_vsync_wait = true` (command line `--present_vsync_wait=true`). The
  log's `Presenting with sync interval` line now names the path. The box stays
  off by default. A census on 2026-11-15 (RTX 3080; 60 Hz and 100 Hz monitors,
  window and fullscreen) could not reproduce the loss on the old path at all,
  so it depends on the display or the graphics driver; the new path does not
  have the wait to lose frames to.

- `make_shaders.py`: closing its own log file raised `OSError: [Errno 5]` once on
  a macOS Desktop folder, after the package and stamp were written; the
  traceback hid the success and left `shader_work/` (game-derived data) behind.
  The close is now guarded, so the work folder is removed as before.

## v1.5.8 — 2026-11-07 (Windows, macOS)

- README build steps corrected by a fresh clone on a Mac (2026-11-07): the
  SDK's `mac-arm64` preset names a bare `clang++` (Apple's, which the SDK
  refuses), so step 2 now spells out the Homebrew compiler; the CLI build
  command named a build preset that does not exist (`mac-arm64`; the SDK's
  are `mac-arm64-release` and friends) and now builds the SDK's binary
  directory; the shader dump (`scripts/renut_shader_dump.sh`, which needs
  `pip install xxhash`) and, on macOS, `scripts/build_dxc_mac.sh` were
  missing from the manual steps although the configure step refuses to run
  without them. `build.ps1` already did all of this on Windows.
- The same fresh clone's dev-tree `futari` (not the .app) died at launch on
  macOS: "Library not loaded: @rpath/librexruntime.dylib". The vendored SDK's
  post-build staging of the runtime dylibs used a CMake expression that is
  empty on Apple; it now copies `librexruntime.dylib` and `libTracyClient.dylib`
  next to the executable (`thirdparty/rexglue-sdk/VENDORED.md`). The bundle
  was never affected: `mac-build/build_app.sh` copies them itself.
- Second macOS dev-tree launch defect from the same clone: the SDK's GPU plugin
  loader asked for `librexgpu-xenos.so` while CMake builds `.dylib`, so the
  staged plugin was "not found". The vendored loader now asks for `.dylib` on
  macOS and the bundle script ships the plugin under that name (bundles up to
  v1.5.7 carried it renamed to `.so`).
- **macOS: `make_shaders.py` works on the Mac** and ships in the macOS zip from
  v1.5.8. Run next to `Futari-<version>.app` it finds the newest app,
  the executable inside it, the compiler in `Contents/lib` and the tool files
  in `Contents/Resources/renut_tools` (the bundle now carries the early-alpha
  pass's two scripts there too), and writes the two-pass `vulkan_spirv.bin`
  into `Contents/MacOS/`. Until now the Mac had only the F2 button's one-pass
  translation. The script's messages name the executable it ran instead of
  always saying `futari.exe`.
- macOS present_vsync census (2026-11-07, M-series MacBook Pro, built-in
  display): four 100 s runs of the default renderer at the title, presenter
  vsync on and off alternately, all read 60.00 fps after the first window
  (58.8 in every first 10 s = start-up). Unlike Windows, the Mac loses nothing
  to the presenter wait, so macOS keeps following the `vsync` line.
- `scripts/stage_win_zip.sh`: Renut writes `pipeline_list.bin` (its pipeline
  list) next to the exe at shutdown, so the Renut-up boot check left one in the
  stage and the first v1.5.7 Windows zip carried it; the script now removes
  what the boot checks wrote and runs the shipping rules once more on what it
  zips. The published v1.5.7 zip was staged with this fix.

## v1.5.7 — 2026-11-07 (Windows, macOS)

- **Windows: the window no longer waits for the display's refresh by default**
  (`present_vsync = false`, now its own `[Display]` line). With the wait on, a
  36 s to 100 s census of the default renderer read 58 to 59 of the game's 60
  frames a second on a 59.94 Hz panel, title and attract demo alike, with
  either vblank worker; with it off the game holds 60.00 (the game paces
  itself with its own 60 Hz vblank clock, `vsync`, which stays on). Windowed,
  the desktop composes the picture, so nothing tears; fullscreen on a
  fixed-refresh panel may, which is what turning the box back on is for. The
  F2 VSync box is this switch on the default renderer (it used to set the
  guest pacing `vsync` as well, which off runs the game as fast as the
  machine goes); `present_vsync` leaves the managed block for the `[Display]`
  section. An older ini without the line gets the new default; a
  `present_vsync = false` saved in its managed block still wins. macOS keeps
  following the `vsync` line (not measured there).
- First end-to-end run of `build.ps1` on a fresh clone (Windows, 2026-11-07):
  clone, dxc-bin fetch, SDK CLI, ISO extraction, codegen, shader dump,
  configure, build, boot all passed. The script now refuses to start with under
  8 GB free on the repository's drive (the first run died mid-build with the
  drive full: "The paging file is too small for this operation to complete")
  and names the harmless `'vswhere.exe' is not recognized` line Visual Studio's
  developer shell prints on some machines.
- The vendored SDK no longer passes a GNU-style `-Wall -Wextra` to clang-cl,
  which reads `-Wall` as MSVC's `/Wall` (every warning clang has): a build log
  carried about 170,000 `-Wc++98-compat` lines. The flags go through
  `/clang:` now; nothing compiled differently.
- The same build log showed clang-cl dropping two more of the SDK's flags:
  `-ffp-model=strict` ("unknown argument ignored") and `-O3` ("argument
  unused"). Every Windows build so far compiled at CMake's `/O2` with the
  default `/fp:precise` floating-point model, while the macOS build (clang++)
  had strict FP and `-O3` as the SDK intends. On the MSVC frontend the SDK now
  passes `/fp:strict` (clang-cl's alias of the same model) and `/clang:-O3`.
  Verified on full rebuilds of the release tree: the stage checks pass (release
  shader table, Renut up on a lent package, translator, default renderer alive),
  both renderers boot and run clean, and the default renderer's `[vblank]`
  frame-rate lines over 36 s are the same within noise for strict + `-O3`,
  `-O3` alone, the flags as shipped, and the shipped v1.5.6 exe itself (57 to
  59 fps at the title with the default ini). A note from that census: the
  shipped exe reads 60.0 only with the test install's own `present_vsync =
  false`; with the default ini's presenter vsync it reads the same 58 to 59.
- README: the top states what the exe does today instead of what v1.5.5 added,
  "Just want to play?" is four steps, and the two fixed recompiler issues are a
  paragraph. The GitHub page's description, topics and homepage link (releases)
  were refreshed and the unused Projects tab turned off.
- The log line that says Renut fell back to the default renderer now starts with
  `[renut-fallback]`, so a log can be searched for it; the Windows stage script
  keys on that token, and with `RENUT_PKG=<folder>` lends the staged exe a shader
  package made by the build to prove Renut comes up (nothing of it is zipped).
- A first automated test: the futari.ini merge (what F2 and F4 saves write back)
  is checked on every push in `tests/ini_merge_test.cpp`.

## v1.5.6 — 2026-11-07 (Windows, macOS)

- **Renut: the VSync box works, and Renut has its own vsync line.** On Renut the F2
  VSync box always showed off and its save changed nothing, on Windows and macOS
  alike: the `vsync` setting it read belongs to the default renderer's plugin,
  which a Renut session never loads, and Renut's own switch was wired to nothing.
  futari.ini now has a `renut_vsync` line under `[Display]`, off by default
  (frames shown at once, the lowest latency, as Renut always ran): on waits for
  the display's refresh, which can hitch on a panel that is not exactly 60 Hz.
  While Renut runs, the F2 VSync box is that switch, saves it, and it takes
  effect at once; on the default renderer the box is the `vsync` line as before.
  The F4 overlay leaves its VSync row out on Renut (`renut_vsync` is in its
  list). An old ini without the line keeps Renut off, and the next save adds it.
- **macOS: the bundle is named and versioned.** It is now `Futari-<version>.app`,
  and Finder's Get Info shows the version plus the exact build it was made from
  (`1.5.5` on a release, `1.5.5-11-gc28d0ee` for a build between releases). The
  staging script takes both from the checkout instead of a number typed into it.
- **Renut falls back to the default renderer when its shaders are not there.**
  With `futari_renderer = renut` but no `vulkan_spirv.bin` beside the exe, or one
  made by another build of the port, the game used to start on Renut and draw a
  black screen with only shader misses in the log. It now starts on the default
  renderer for that session, the log says why in one `[warning]` line, and the
  F2 settings screen says so above the shader button. Prepare or redo the
  shaders there and start the game again to get Renut. A package without its
  stamp (one made by `make_shaders.py`) still runs on Renut as before.
- **Renut's boot names its steps in the log.** One `Host device:` line before
  each step of the host device setup after the swapchain, then `Renderer: host
  device ready` and `Renderer: presenting`, so a crash in a GPU driver during
  start-up (#8, an AMD Renoir laptop: the log ended at the swapchain) names the
  step it died in.
- **The F4 settings overlay uses the F2 screen's font.** It drew with the SDK's
  10 px bitmap font stretched by `overlay_scale`, tiny beside the setup and
  settings screens. It now draws with the same Roboto font at the size F2 picks
  for the window height, and its layout scales with it. `overlay_scale` no
  longer applies to it (it still does where no app font is set).
- **The default renderer logs the game's own frame rate.** Every 10 seconds a
  `[vblank]` line counts the guest vblanks delivered, any bursts (a wake of the
  timer that delivered more than one), stalls of 250 ms or more, and the game's
  Swaps as a frame rate. A log can now show whether the game itself runs at 60,
  which the window's own 60 Hz never proved (#8). Renut had its own such line.
- **The guest vblank timer runs above the game's threads and sleeps to the exact
  vblank** (`vsync_sleep_exact`, on by default; `false` restores the old worker:
  normal priority, 1 ms steps). On a busy or laptop machine the old worker could
  wake late and deliver several vblanks in one burst, which the game can take as
  one tick. The cure is the one Renut's vblank thread already used. On the
  development PC the old worker showed no bursts even under a full above-normal
  CPU load, so this is a precaution whose effect the new log line will show on
  the machines that report slow play; a gap of 250 ms or more is now treated as a
  stall and not caught up in a burst.

## v1.5.5 — 2026-11-04 (Windows, macOS)

A second renderer, opt-in, and a setup screen inside the exe that replaces the
batch file as the way in. The renderer is a response to the first gameplay
report from a player, that the game felt slower than on a 360 (#8), and to
futari-linux's Steam Deck measurements of the same renderer against this
port's emulated GPU (#6).
The setup screen answers the first test build: its separate shader translator
was quarantined by Windows Defender, so nothing ships beside `futari.exe` any
more. Three Windows test builds went out first (v1.5.5-rc1 to rc3, 2026-11-03)
and what they turned up is folded in below. The default renderer is unchanged,
there are no game-logic changes, and with the new renderer linked the shipped
binaries are now distributed under the GPL-3.0 (last bullet).

- **A second renderer, Renut, opt-in.** The default renderer emulates the Xbox
  360's GPU, which is faithful but heavy. Renut instead draws the game's own
  Direct3D calls directly through Vulkan, with the game's own shaders: lighter on
  the CPU and with less input lag. It is masterspike52's
  [reNut](https://github.com/masterspike52/reNut), as ChanseyIsTheBest's
  [futari-nx](https://github.com/ChanseyIsTheBest/futari-nx) taught it this game
  and as cerroverb's [futari-linux](https://github.com/cerroverb/futari-linux)
  carries it; futari-linux's copy is the one vendored here, in
  `src/renut_engine/`. Turn it on in the F2 settings screen, or with
  `futari_renderer = renut` at the top of `futari.ini` (above the first
  `[section]`), or with `--futari_renderer=renut` on the command line; delete the
  line to go back. It needs a Vulkan 1.2 driver, and it is Vulkan-only: its
  Direct3D 12 backend would have no shaders to draw with. On the Mac it draws
  through MoltenVK, Vulkan over Metal, like the default renderer: the same
  switch turns it on, and the macOS setup screen has the shader step too, with
  the DirectX Shader Compiler built from source and bundled in the app
  (`scripts/build_dxc_mac.sh`; no macOS binary of it exists to download).
  Apple GPUs have no geometry shaders, which Renut uses to turn the game's
  rectangle lists (every sprite and bullet) into quads, so on the Mac they go
  through tessellation instead, a hull and domain shader pair with the same
  arithmetic; point sprites have the same pair, though Futari draws none. It
  renders at 1x (the window's points, upscaled by macOS) as the default
  renderer does. Played on this Mac in Black Label and compared to the default
  renderer in Original stage 1: the picture matches. **Treat Renut on macOS as
  experimental:** MoltenVK runs tessellation as a compute pass plus a draw for
  every rectangle-list draw call, and in a heavy Black Label scene the frame
  rate fell to between 41 and 55 fps on an M3 Max where the default renderer
  holds 60. The default renderer stays the default on the Mac.
- **Renut's shaders are made from your own game, on your PC.** The game's
  shaders are game data, so no zip carries them: the public build ships the
  renderer's shader table only, and the setup screen translates the shaders out
  of your own executables into `vulkan_spirv.bin` beside the exe, in a few
  seconds. The translator (XenosRecomp) is built into `futari.exe` and loads the
  DirectX Shader Compiler from `renut_tools\dxcompiler.dll` only while it runs.
  The file must match the build, so after every update press F2 and "Redo the
  shaders". Without the file Renut shows a black game and says why in the log;
  the default renderer does not need it.
- **A setup screen inside `futari.exe`.** rc1 shipped the translator as its own
  `XenosRecomp.exe`, and on a stock Windows PC Defender quarantined it as
  `Trojan:Win32/Bearfoos.B!ml` (a false positive), so Renut stayed black for
  every rc1 tester; and the batch-file route always needed Python. Now: unzip,
  double-click `futari.exe`, and with no game data in place it opens a screen
  instead of the game. Pick your disc `.iso`, the install folder copied off your
  own console, or an already-extracted game folder, with the normal Windows file
  dialog or by typing the path; the game data goes into `assets\`, your DLC into
  `dlc\`, the shaders are prepared, and Play starts the game. No Python, no batch
  file, and nothing ships beside `futari.exe` that an antivirus can judge on its
  own (`renut_tools\` holds the compiler DLL, a shader header and two Python
  scripts). The extractor is a C++ port of `extract_iso.py` with the same checks
  and refusals: a console install is verified against its own hash tree, a
  folder holding only DLC or a file that is not a disc image is refused with a
  message saying so. `--futari_setup` opens the screen with game data already in
  place, and `--futari_setup_source=<path>` extracts that source and plays
  without a click.
- **A settings screen on F2**, in the game or from the setup screen: renderer
  (default or Renut), fullscreen, vsync, window size, the DLC found in `dlc\`,
  and the shader package with its "Redo the shaders" button. Save writes
  `futari.ini`, including the `futari_renderer = renut` line, so turning Renut
  on needs no hand-editing. The renderer and window size apply at the next
  start.
- **`extract_assets.bat` stays as the command-line route, and is more
  forgiving.** It now ends by translating the shaders (with one more
  optimisation pass than the setup screen; the picture is the same), accepts an
  already-extracted game folder (before, such a folder installed only its DLC
  and the batch file still said `[DONE]`), says plainly when a source holds DLC
  and no game, and with nothing dragged on and `assets\` in place it only redoes
  the shaders. A failed shader step no longer reads as a failed extraction: the
  game data is fine and only Renut lacks its shaders.
- **A saved VSync-off setting no longer sticks when `vsync = true` is edited
  back in.** The F4 VSync checkbox sets both `vsync` and `present_vsync`, and
  "Save to config" wrote the second into the managed block of `futari.ini` as
  well. The managed block is read last, so after saving with VSync off and later
  hand-editing `vsync = true` under `[Display]`, the game paced at 60 but the
  window still presented immediately and tore. `present_vsync` is now written
  only when it deliberately differs from `vsync` (the variable refresh rate
  case). An existing `present_vsync = false` line in the managed block keeps
  working; delete it, or save once from F4, to follow `vsync` again.
- **The log shows the Direct3D 12 present path.** One line when the swap chain
  is created (size, buffer count, whether tearing is supported) and one whenever
  the present path changes (sync interval and present flags), so a tearing or
  frame rate report can be read off the log. Vulkan already logged its
  presentation mode.
- **`RUN.txt` fixes.** F11 is fullscreen (Alt+Enter presses START, since Enter is
  the keyboard's Start), and the extractor's messages now give DUMPING.md's
  GitHub address instead of naming a file that is not in the zip. DUMPING.md
  gained Route C, the already-extracted folder.
- **The shipped binaries are now GPL-3.0.** Renut is GPL-3.0 as futari-nx and
  futari-linux carry it, and a build that links it (the default, from this
  version) is a combined work distributed under that licence. reNut itself has
  no licence file; masterspike52 granted its reuse for this port in
  [masterspike52/reNut#74](https://github.com/masterspike52/reNut/issues/74).
  This repository's own files stay under the BSD 3-Clause licence, and nothing
  about the game changes: the GPL grants no rights to Cave's code, recompiled or
  not. NOTICE.md says which files are which; `THIRD-PARTY-NOTICES.txt`, which
  ships in both zips, carries the full GPL-3.0 text, credits every project in
  Renut's lineage and the libraries it brings (plume, XenosRecomp, the DirectX
  Shader Compiler), and points at this repository at the v1.5.5 tag as the
  complete corresponding source.

- **The screens take a pad, and look like part of the game.** The setup and
  settings screens navigate with a controller (d-pad or stick to move, A to
  choose, B to go back) as well as the keyboard and mouse, and each page starts
  with the obvious control focused. While a screen is up the game sees nothing
  from the pad, and a button held when it opens is ignored until released, so
  pressing Play never fires into the title. The screens draw in Roboto instead
  of the SDK's scaled 10 px bitmap font (Dear ImGui's own copy, Latin subset,
  Apache-2.0, `dist/Roboto.LICENSE`). The settings page has a "Check for
  updates" button, which asks GitHub for the latest release only when pressed
  (one request, a plain `futari_recomp/<version>` User-Agent, nothing else
  sent) and offers to open the release page; a test build counts as older
  than the release it leads to. And `vulkan_spirv.bin` now carries a stamp,
  `vulkan_spirv.stamp` beside it, naming the build that made it: a package
  from another build or a different size is called stale by name in the log
  and on the settings page, and the setup flow redoes it by itself, where
  before a stale package showed only as shader misses in the log.
  `make_shaders.py` writes the stamp too (through a new `--futari_renut_stamp`
  tool mode of the exe), so the two-pass package from `extract_assets.bat` is
  not mistaken for a stale one.

- **After a console-install extraction the game starts in a fresh process.**
  Pressing Play right after the setup screen had read and hash-checked a
  console install in the same process ended in an access violation a second
  into the game in about four runs of ten on Windows (the same guest address
  every time, a null pointer chain), while plain starts, the disc-image route
  and the extracted-folder route never did, nor did a 30 s idle wait before
  Play. The cause is not understood; what the data allows is a workaround that
  removes the condition: on that route Play now starts a new `futari.exe` on
  the extracted data with the same options and this one exits (the log says
  "restarting the game in a fresh process"). Ten of ten runs survived with
  it, against four crashes of ten without. The other routes are unchanged.
- **Fix: the game's clock starts when the game does.** The guest tick count
  took its host baseline at process start, so the first guest clock query
  absorbed every second spent in the setup screen, scaled to the 50 MHz
  timebase: a 25 s hash check handed the game a clock already 25 s into its
  boot, and the timebase's low 32 bits wrap every 86 s. It now restarts when
  the runtime is set up, so a launcher start and a plain start give the game
  the same clock. This was the one route-length-dependent difference a code
  read found while chasing the one access violation on the console-install
  route; it is a parity fix, not a proven cause, and that limit stays listed.
  The log also prints the host uptime at Play, so a future crash log shows how
  long the setup phase was.

Known limits in this release: Renut is Vulkan-only; the setup screen's
shader step is one translation pass where `extract_assets.bat` runs two around
an early-alpha rewrite, so a few pixel shaders run slower that way, with the
same picture.

For builders (`docs/NOTES_renut_port_scoping.md`, `docs/NOTES_launcher.md`):

- `FUTARI_RENUT_RENDERER` (on) links Renut, with plume (MIT) and XenosRecomp
  (MIT) vendored under `thirdparty/`. A public zip must come from a tree
  configured with `-DFUTARI_RENUT_RELEASE_SHADERS=ON`, which ships the shader
  table and no game shader; `scripts/stage_win_zip.sh <version>` stages the
  Windows zip from such a tree and refuses any other, and boot-checks both
  renderers. A development tree builds the shaders in from
  `scripts/renut_shader_dump.sh`'s dump of your own game (never committed) and
  needs the dxc-bin Windows binaries, which are not in the repository.
- SDK additions in the vendored tree, ported from futari-linux's SDK fork, all
  inert unless set: a frame latency probe (`rex/frame_latency.h`), a guest swap
  counter with a deterministic one-vblank-per-swap mode (`vblank_per_swap`), and
  a late input read (`input_frame_read_delay_us`, default 0).
- New tool modes on the exe: `--futari_renut_dump_shaders=<dir>` (write the
  game's 42 shader containers and exit) and `--futari_renut_translate`; and
  dev aids `--futari_renut_capture_path` / `--futari_renut_capture_after_s`.
- Caught before any release: every Renut-era development build crashed on the
  default renderer a few seconds after boot, because Renut's overlay compiled a
  second Dear ImGui into the exe and the title hint dialog linked to it. That
  copy now lives in its own namespace. `stage_win_zip.sh` checks the default
  renderer is still alive at 20 s for that reason.

## v1.5.4 — 2026-11-02 (Windows, macOS)

One renderer fix, prompted by the first bug report from a player, and one platform
decision. SDK change in the vendored tree, no game-logic changes, and no codegen
regen needed. The fix was boot-checked on all three platforms: Direct3D 12 now
presents on the vertical blank, the Steam Deck swapchain moved from immediate to
mailbox, and macOS (MoltenVK) from immediate to FIFO.

- **Linux and Steam Deck are handed over to [futari-linux](https://github.com/cerroverb/futari-linux).** cerroverb
  maintains a native-renderer port of the same game (reNut's Direct3D-level
  renderer on Vulkan, from ChanseyIsTheBest's futari-nx) and measured it against
  this port's v1.5.3 Deck bundle: 23 % of one core versus 324 %, 5.4 W versus
  13.8 W, both at 60 fps. The emulated Xenos GPU path was never the right thing
  for a handheld, so from this version the releases carry Windows and macOS
  bundles only and the docs point Linux and Steam Deck players at futari-linux
  (#6). The `linux-amd64` preset stays in the tree and still builds; it is just
  no longer a supported target.

- **VSync now actually syncs the window to the monitor.** `vsync = true` paced
  the game at 60 but never reached the host swap chain: the SDK presenter always
  presented immediately with tearing allowed (sync interval 0 plus
  `DXGI_PRESENT_ALLOW_TEARING`, chosen upstream for variable refresh rate
  displays). On a fixed 60Hz monitor that showed as a tear line near the top of
  the screen, and while any overlay was drawn (the title-screen exit hint, a
  toast) the UI thread re-presented every vblank on top of the guest frames, so
  external counters read about 120 FPS (#5). A new SDK cvar `present_vsync`
  (default on) makes Direct3D 12 present on the vertical blank without the
  tearing flag, and Vulkan skip the immediate and FIFO-relaxed present modes;
  `DXGI_PRESENT_RESTART` keeps late guest frames from queueing behind a UI
  re-present. The `vsync` line in `futari.ini` and the F4 VSync checkbox set
  both the guest pacing and the host present. Players on variable refresh rate
  displays can keep 60 fps pacing but restore immediate presentation with
  `present_vsync = false` in the F4 cvar list (it persists in the managed block
  of `futari.ini`). SDK change, in-tree; upstream note in
  [docs/upstream/host-vsync.md](docs/upstream/host-vsync.md).

## v1.5.3 — 2026-10-29

The port's first outside contribution, plus a much shorter road to a build. No
SDK, renderer or game-logic changes, and no codegen regen needed.

- **Exit from the title screen with B or Esc.** The console title screen only
  accepts START/A, so on PC the only way out was the window's close button or a
  window-manager shortcut — awkward in fullscreen and with a controller. Like
  CAVE's own PC ports, the idle title now shows "Press B or Esc to exit." in the
  bottom-right corner and quits on **B** from any connected pad or on **Escape**
  on the keyboard. Escape is rebindable as `bind_title_exit` in the F4 settings
  overlay, and the hint follows the bind live. Exit takes the same shutdown path
  as the title-bar close button. B only fires on a fresh press (a B held over
  from backing out of the menus is ignored), and while an interactive SDK
  overlay is open (settings, console, debug, achievements) B and Esc belong to
  the overlay and the hint is hidden. Everything else on the title, in the menus
  and in gameplay is unchanged. Implemented by overriding the title's idle-state
  function (`sub_821CBFF0`) from `main.cpp`: generated guest functions are weak,
  so a strong definition takes over the dispatch entry without touching the
  recompiler output. Contributed by itemzer0 (#3); tested on Linux by the
  author, build-verified on macOS.
- **Bundles are published on GitHub Releases.** Until now the per-OS zips went
  only to a private download share and everyone else was told to build from
  source. The zips are now attached to each release, with the condition they
  always carried: they contain the game's own program code, recompiled, so they
  are for people who own the game. No game *data* is in them, as before. See the
  README's Legal section and PORTS.md.
- **One-shot Windows build: `build.ps1`.** Installs the missing toolchain via
  winget (Git, Python, CMake, Ninja, LLVM, VS 2022 Build Tools), enters the VS
  developer environment, checks out the submodules and fixes the libmspack
  symlink gotcha, builds the SDK CLI, extracts your ISO or console dump, runs
  `regen.sh`, configures and builds. `build.bat` wraps it for a double-click.
- **`win-amd64-*` presets now use clang-cl.** They used to name `clang++`, which
  does not build this project, so Windows was the one platform with no working
  preset. `cmake --preset win-amd64-release` replaces the hand-typed configure
  line; the build lands in `out/build/win-amd64-release/`.
- **Script and doc fixes from a readability review.** `build.ps1` resolves a
  relative `-GameSource` before changing directory, refuses a ZIP download (no
  `.git`, so no submodules) with a hint, and re-checks the CMake version after
  entering the VS developer shell. `extract_assets.bat` runs each Python
  candidate instead of trusting `where` (the Microsoft Store stub exits 9009),
  survives a dragged path containing `)`, and no longer claims `futari.exe` is
  ready when there is nothing built. `build_module_hints.sh` no longer overwrites
  the committed hint files with unfiltered seeds mid-run. `build_app.sh` fails
  on a failed codesign, regenerates the third-party notices every time instead
  of only when missing, derives the build and SDK dirs from the checkout it lives
  in, and uses the repo's own icon. `regen.sh` finds the SDK CLI for every
  platform and no longer falls back to a sibling SDK checkout. The LGPL written
  offer in `THIRD-PARTY-NOTICES.txt` now points at this repository's vendored
  SDK rather than upstream, which lacks the fixes the bundles need. Removed the
  unused `futari_manifest.toml` (`regen.sh` writes its own manifests) and the
  private family-and-friends `RUN.ff.txt`; added `dist/dlc-README.txt` (ships
  as `dlc/README.txt`), which `RUN.txt` had referred to without it existing;
  README gains the macOS/Linux
  build steps and a truthful release line.
- **`build.ps1` finds Git's `bash.exe` whichever `git.exe` PATH names.** Its
  first real run stopped at the toolchain check on a machine whose PATH put
  `Git\mingw64\bin\git.exe` ahead of `Git\cmd\git.exe`; it now walks up the
  parents until bash appears.

## v1.5.2 — 2026-08-11 (Windows, macOS, Steam Deck)

Clears the README's last known issue. Bundles for all three platforms were
restaged from this tag the same day the repository went public; the Steam Deck
build was boot-verified on the device.

- **The shell's only codegen fatal is gone.** The README's one known issue —
  the split block at `0x82081778` whose branch back into `sub_82081658`'s loop
  could not be expressed — turned out to rest on a pointer-scan false
  positive: the sole "pointer" to that address in the image is a
  `lwz r16,0x1778(r8)` instruction whose encoding aliases the address. The
  address is now declared a chunk of its parent, and the vendored SDK's
  half-built chunk mechanism was completed to honour it: a chunk claims its
  range (blocking the PDATA, exception-handler, gapfill, and pointer-scan
  paths from re-splitting it) without emitting a function, a dispatch entry,
  or the fatal. The generated shell changes by exactly one removed function;
  all 8 modules and the shell boot unchanged.

## v1.5.1 — 2026-08-11 (Windows, macOS, Steam Deck)

Extraction tooling and the macOS tag fix, cut mid-test-week for further testing.
No renderer or game-logic changes. Bundles were restaged from this tag on all
three platforms the same day; the Windows and Deck bundles now carry the
extraction tooling so the dump-your-own-copy route can be tested from them.

- **The extractor now reads console disc installs directly — no god2iso, no
  Velocity.** Dumping your own copy is now: install the disc on the console,
  copy the game's `Content\...\435A07D7` folder to your PC, and drag it onto
  `extract_assets.bat`. `scripts/extract_iso.py` reads the Games on Demand
  (SVOD) container natively, verifies the copy against the container's own
  SHA-1 hash tree first (a corrupt or truncated copy is refused up front, with
  the exact file named), and installs any marketplace DLC packages it finds
  into `dlc/` after checking each one really is DLC for this game. Validated
  against a real console install: all 9 executables match the checksums in
  DUMPING.md, and the extracted tree is byte-identical to a disc rip's.
- **ISO extraction produced garbage for every file; fixed.** XDVDFS sector
  numbers are relative to the partition, but the script based reads at the
  volume descriptor's own offset — 32 sectors (0x10000 bytes) too late, for
  every file, since the first release. It cannot ever have produced a correct
  extraction; working dumps historically came from the extract-xiso tooling
  this repo once vendored. An XGD2 rip (partition at 0xFD90000) now extracts
  correctly, byte-identical to the console-install route.
- **macOS builds from the tag work again.** The vendored SDK's version-pin file
  was named `VERSION`, the SDK root is on the include path, and APFS is
  case-insensitive — so libc++'s own `#include <version>` resolved to our data
  file and every macOS translation unit failed to compile. The file is now
  `REXGLUE_VERSION`, which no standard header will ever collide with. The
  shipped v1.5.0 macOS bundle already carried this fix (applied post-tag);
  v1.5.1 is the first tag that builds clean on macOS as checked out.

## v1.5.0 — 2026-08-09 (family & friends test round before going public)

- **Bundles gain `gamecontrollerdb.txt`** — the community
  [SDL_GameControllerDB](https://github.com/mdqinc/SDL_GameControllerDB)
  (Zlib licence, snapshot `629ccc7`, 2,254 mappings, tracked at
  `dist/gamecontrollerdb.txt`). The SDL input driver loads it from beside the
  exe, adding recognition for gamepads SDL3 doesn't know natively, and the
  startup warning about the file being absent goes away. Listed in
  THIRD-PARTY-NOTICES.txt.

- **The SDK is vendored.** `thirdparty/rexglue-sdk` is no longer a submodule
  pointing at a private fork — the tree itself is in the repo, taken verbatim
  from the fork at v0.9.3.1 (see `thirdparty/rexglue-sdk/VENDORED.md` for the
  documented deviations). A public clone now resolves every dependency.
- **One ini again.** v1.4.2 split the overlay's save target into
  `futari_cvars.ini` because the SDK's save was a truncating flat rewrite. The
  save now goes through a merge writer: F4's "Save to config" updates the
  friendly lines in `futari.ini` in place (comments and `[Storage]` intact) and
  keeps any other overlay-modified cvars in a marked block at the top of the
  file. A leftover `futari_cvars.ini` is loaded once at startup and parked as
  `.bak`. The write is temp-file + rename, so a crash mid-save cannot truncate
  the file.

## v1.4.2 — 2026-08-08 (source release; no new bundles yet)

A pre-publication pass over the repository. No renderer or game-logic changes, so
the v1.4.1 bundles remain current for players until these fixes are packaged.

**Two bugs worth a rebuild**
- **The in-game settings overlay no longer destroys `futari.ini`.** The SDK
  defaults its own cvar file to `<exe>/futari.ini` — the same file the game reads
  and the player edits — and F4's "Save to config" rewrote it as a flat cvar list
  with a truncating write. `[Storage]` went with it, and because `user_data_path`
  is not a cvar, saves silently relocated to `Documents\futari` on the next
  launch. The SDK now gets its own `futari_cvars.ini`.
- **`extract_iso.py` no longer reports a truncated extraction as success.** It
  compared nothing: the write loop broke on a short read, then logged the size
  from the directory table rather than the bytes written, and exited 0. A split or
  aborted rip produced empty files, a green log, and a confusing codegen failure
  hours later. It now reports each truncated file and exits non-zero, and rejects
  directory-table entries whose names would write outside the output directory.
- Quoted paths in `futari.ini` now work (`user_data_path = "D:\Futari Saves"`),
  matching the SDK's own parser for that file.

**Licensing and legal accuracy**
- `THIRD-PARTY-NOTICES.txt` is new, generated by `scripts/gen_third_party_notices.sh`
  and shipped in bundles. The runtime statically links FFmpeg and libmspack, both
  LGPL-2.1, so a written offer of source was required and absent; ~20 permissive
  components had no notice either. Bundles carried two lines of legal text before
  this. macOS bundles now also ship MoltenVK's Apache-2.0 licence, and the build
  fails rather than omitting it.
- **"No game content" is now stated accurately.** The repository does contain two
  game-derived files — `screenshots/title.png` and `src/futari.ico`, the latter
  compiled into every Windows binary — and the bundles necessarily contain the
  game's own program code, recompiled. Both are now said plainly in the README,
  `NOTICE.md`, `dist/RUN.txt` and `PORTS.md` rule 2. `NOTICE.md` also carves the
  icon out of the BSD-3 grant, which previously covered all of `src/`.

**Repository hygiene**
- Personal paths and machine aliases removed from `PORTS.md` throughout the
  history, and an internal workspace log removed from the trees of the v1.3.2–v1.4.1
  tags. The two vendored `extract-xiso` binaries are gone from every tag.

## v1.4.1 — 2026-08-07 (Windows, macOS, Steam Deck)

All three platforms rebuilt on SDK v0.9.3.1 (up from v0.9.2), plus packaging fixes.
The SDK bump carries a cvar fix and a macOS link fix, but an A/B of the two runtimes
showed no behaviour change for futari — the value here is in the packaging.

**Windows**
- The bundle no longer ships development leftovers: ~64 MB of superseded binary
  backups, an instrumented reference exe, the Tracy profiler DLL, 212 of the
  developer's own run logs, and a machine-local shortcut. 927.6 MB → 908.5 MB.
- Packed under a proper top-level folder with standard forward-slash entries
  (v1.4.0 had non-spec backslash entries).
- `RUN.txt` no longer shows `???` where dashes belong.

**Steam Deck / Linux** — the v1.4.0 bundle had three real problems, all fixed:
- **The launcher only worked from one directory.** It hardcoded the absolute path
  the build happened to be tested from, so extracting the zip anywhere else could
  not start the game. It now resolves its own location. `futari.ini` no longer
  pins an absolute `game_data_root` either.
- **The shipped runtime was the wrong build** — `librexruntime.so` identified as
  `rexglue-v0.8.3` while the game binary was built against v0.9.0-dev and the GPU
  plugin is v0.9-only. Every component now comes from one v0.9.3.1 build.
- **The zip lost Unix file modes and used backslash separators**, so the launcher
  arrived non-executable and paths needed repairing by hand. Packed with `zip -X`
  now, which preserves both.

**macOS** — this one turned out to be broken *before* v1.4.1, and the rebuild is
what surfaced it:
- **The GPU plugin was never in the bundle.** SDK v0.9 split the renderer out of
  the runtime, but `mac-build/build_app.sh` predates that and never staged it, so
  the app started and died with `Failed to load GPU plugin 'xenos'`. **v1.4.0
  shipped this way** — macOS has had no working renderer since the v0.9 migration.
  The plugin is staged now, deliberately renamed `.dylib` → `.so`, because the
  SDK's `PluginFileName()` asks for `.so` on every non-Windows platform including
  macOS. That rename is a workaround; the fix belongs in the SDK.
- **The bundle shipped a mismatched runtime.** The script preferred the
  `REXSDK_DIR` environment variable over the pinned submodule, so a v0.8.5.1
  `librexruntime.dylib` landed next to a v0.9.3.1 executable and dyld refused to
  launch it. The submodule now wins, and the build fails outright if the
  executable and runtime report different SDK versions.

`libTracyClient.dylib` stays — the app and runtime link against it.

Verified on an M3 Max: GPU plugin loads, MoltenVK initialises, all 8 modules
register, DLC installs, no errors in the log.

## v1.4.0 — 2026-08-05 (Windows, macOS, Steam Deck)

First release on the SDK v0.9 line: upstream v0.9.0 merge with XMA audio fixes,
manual switch-table support, a DLL indirect-call fix, SDL3 windowing, and the
split of the GPU backend into the `rexgpu-xenos` plugin.

## Earlier

See the `v1.0.x`–`v1.3.x` tags. v1.3.x tracked the SDK v0.8 line; the recompiler
jump-table bug that crashed game-mode entry was fixed during it.
