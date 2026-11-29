**Windows and macOS.** Two fixes in the runtime underneath the game, found in the sibling Daytona port. Neither has been seen to go wrong in this port; they are here so that it cannot. Nothing changes in the game itself or in either renderer, and there is no need to hurry to this version.

**What changed since v1.5.13**

- **A rare crash a few seconds into start-up is closed off.** A new game thread and the thread that created it could both set its name at the same moment, and one freed a string the other had already freed. Daytona's macOS build died that way in about one start in ten. This port runs the same code; v1.5.13 started 30 times out of 30 on macOS, so it has not been seen here.
- **macOS and Linux: the game's memory is no longer left behind after it closes.** Every run left its shared memory object registered with the system until the next restart. The name is now removed as soon as the memory is created. On Linux those objects are files under `/dev/shm` that fill it after a few dozen runs; Linux builds of this port come from [futari-linux](https://github.com/cerroverb/futari-linux), which needs the same change.
- **Windows: the binaries do not record where they were built.** The v1.5.13 Windows zip was replaced with such a build on 27 November; this is the first tagged release built that way.

How this release was checked: **Windows** — the staging script's checks (no game data in the zip, no build-machine paths in the binaries, the default renderer and Renut both boot, the shader translator is built in), and the zip's file list is the same as v1.5.13's. **macOS** (M3 Max) — signature verified after the zip round-trip, no build-machine paths, and on the unzipped app: a 25 s boot on the default renderer at 60 fps with no errors, then 30 starts in a row, all up after 8 s with no crash report.

Not checked: Renut on macOS in this version, setup from a disc image on either platform (unchanged since v1.5.13), sound, controllers and play beyond the boot.

Known limits are those of v1.5.13.

Full details in [CHANGELOG.md](https://github.com/springah/futari_recomp/blob/v1.5.14/CHANGELOG.md).

**Install:** unzip anywhere and double-click `futari.exe` (macOS: `Futari-1.5.14.app`; `RUN.txt` inside has the macOS steps). **Upgrading from v1.5.13:** copy your `assets\`, `dlc\` and `futari.ini` into the new folder and start it; if you use Renut press F2 and "Redo the shaders" once (the shader file names the build that made it).

| File | SHA-256 |
|---|---|
| `Mushihimesama-Futari-PC-v1.5.14.zip` | `1836f9fee6145fafaa10aa6b5be27fe265cb832455c35409e0742cd6a7cfd040` |
| `Mushihimesama-Futari-macOS-v1.5.14.zip` | `410a21a85177b9649f7610e2b023449f1001c9592ee94d45fbfc226e4924cee6` |
