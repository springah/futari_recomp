**Windows and macOS.** On Windows, "Check for updates" can now download and install a release by itself, so this is the last version that has to be unzipped by hand. Nothing changes in the game itself or in either renderer.

**What changed since v1.5.14**

- **Windows: "Check for updates" can download and install the release.** When a newer release is found, the Settings page (F2) offers "Download and install": it downloads the Windows zip and its `.sha256` from the release, checks the SHA-256 and replaces the program files next to `futari.exe`. If any file cannot be replaced, everything goes back and nothing is changed. `futari.ini`, the game files and the saved games are not touched. It is never automatic: nothing is asked of the network unless the button is pressed. After an update the Renut shaders need redoing as before (F2, "Redo the shaders"). macOS keeps the plain check and "Open the release page".
- **The settings overlay (F4) no longer opens with "N change(s) need a restart" when nothing was changed.** Settings read from `futari.ini` and the command line at start-up were counted as changes. A setting now counts when it differs from the value the program started with, and stops counting when it is put back.
- **Two fixes that only matter to builds for Linux and the Steam Deck**, which this repository does not ship (see [futari-linux](https://github.com/cerroverb/futari-linux)): Steam's on-screen keyboard no longer opens over the game, and the game quits when the system asks it to.

How this release was checked: **Windows**: the staging script's checks (no game data in the zip, no build-machine paths in the binaries, the default renderer and Renut both boot, the shader translator is built in), and the zip's file list is the same as v1.5.14's. **macOS** (M3 Max): signature verified after the zip round-trip, no build-machine paths, the file list is the same as v1.5.14's, and on the unzipped app: a 25 s boot on the default renderer at 60 fps with no errors, the shaders made by `make_shaders.py` (42), a 25 s boot on Renut with no errors, then 10 starts in a row, all up after 8 s with no crash report.

Not checked: the new download from GitHub itself (it was tested against a local server; this is the first release it can find), the update buttons with a pad or the keyboard, the restart count in the overlay (checked in the Daytona port, which shares the code), setup from a disc image on either platform (unchanged since v1.5.13), sound, controllers and play beyond the boot.

Known limits are those of v1.5.14.

Full details in [CHANGELOG.md](https://github.com/springah/futari_recomp/blob/v1.5.15/CHANGELOG.md).

**Install:** unzip anywhere and double-click `futari.exe` (macOS: `Futari-1.5.15.app`; `RUN.txt` inside has the macOS steps). **Upgrading from v1.5.14:** copy your `assets\`, `dlc\` and `futari.ini` into the new folder and start it; if you use Renut press F2 and "Redo the shaders" once (the shader file names the build that made it).

| File | SHA-256 |
|---|---|
| `Mushihimesama-Futari-PC-v1.5.15.zip` | `636d08526df7d19ff533cafeed63a7560c9e3d919ee65c129443132738ff9274` |
| `Mushihimesama-Futari-macOS-v1.5.15.zip` | `3ac805b145c77607e79f2dc424d7831efba0730352979d1bd74b97f244722f22` |
