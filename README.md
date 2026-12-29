# Beet 64

[![Beet waving in Sunwheel Farm on the title screen](assets/Title.jpg)](https://nearbycoder.github.io/beet-64/)

**[Download for Windows](https://github.com/nearbycoder/beet-64/releases/latest/download/Beet64-Windows.zip)** · [Explore the worlds](https://nearbycoder.github.io/beet-64/) · [Gameplay video](https://nearbycoder.github.io/beet-64/media/beet-64.mp4) · [Releases and checksums](https://github.com/nearbycoder/beet-64/releases/latest)

Jump through the paintings in Rootspire Castle and bring 96 baby beets home. Each of the 24 courses has four rescues. Race from a starting gate, carry a parcel across moving platforms, search for a hiding place or take on a guardian. Across the six galleries you can collect 534 seeds, reach 63 checkpoints and challenge six minibosses and six bosses.

## Play on Windows

Get **[Beet64-Windows.zip](https://github.com/nearbycoder/beet-64/releases/latest/download/Beet64-Windows.zip)** (375 MiB). Extract the **whole** ZIP, then open **Beet 64 → Beet64.exe**. In a local build the launcher is in `Builds/Windows`. Keep the Engine and Beet64 folders beside the launcher. The game requires 64-bit Windows and a DirectX 12 GPU with Shader Model 6. The ZIP includes the Microsoft x64 runtime installer under `Engine/Extras/Redist/en-us`.

Follow the path to the golden key, enter the castle and turn left through the green door. Jump into **Sunwheel Farm**. Cross the bridge, turn left and climb the two stumps for an early rescue. To practice wall kicks, visit the blue arrow walls on the left side of the castle grounds.

| Action | Keyboard and mouse | Xbox controller | Windows touchscreen |
| --- | --- | --- | --- |
| Move | W A S D | Left stick | Left thumb |
| Look | Mouse or arrow keys | Right stick | Swipe, or drag while holding Jump |
| Zoom | Mouse wheel | D-pad up or down | Pinch or spread on open space on the right |
| Jump, double jump or wall kick | Space | A or RB | Jump |
| Dash | Shift or left click | X or RT | Dash |
| Slam in midair | C, Ctrl or right click | B | Slam |
| Face the objective | Hold F | Hold Y or LT | Hold Focus |
| Center camera | R | Press right stick | Camera button |
| Castle map or rescue journal | M | LB | Map button |
| Pause and save | Esc or P | Menu | Pause button |
| Select or go back | Enter or Esc | A or B | Tap an option or Back |

Hold Jump for height. Press again in midair for a spin, or at a wall to kick away and regain your double jump. Use **Options → Camera & controls** to set the mouse, stick and swipe speeds independently, adjust stick drift, invert vertical look or change vibration. The game switches prompts as you change devices. [Open the illustrated controls](assets/Controls.png) or [read the player guide](Play.txt).

| Orchard Gallery | Sunwheel Farm with touch controls |
| --- | --- |
| ![Animated paintings behind the Orchard door](assets/Gallery.jpg) | ![Touch controls around the edges of Sunwheel Farm](assets/Touch.jpg) |
| **Aurora Ascent** | **The Graft Throne** |
| ![A snowy path leading through floating hoops](assets/Aurora.jpg) | ![King Nightshade preparing an attack](assets/Guardian.jpg) |

## Progress

* Rescue two babies and defeat the guardian, if present, to ring the harvest bell. Dodge until the guardian sees stars, then dash or stomp.
* To unseal a gallery's fourth painting, rescue at least one baby in each of the first three paintings, rescue six across those paintings in total, and defeat the miniboss in the second. The fourth guardian holds the next key.
* Open the castle map to travel to unlocked doors. Inside a painting, choose a rescue in the journal and hold Focus to face the next target.
* **Continue** returns to the castle. Reenter the painting to resume from a checkpoint. **Play again** restarts the course and keeps lifetime rescues and seeds.
* Local saves live in `%LOCALAPPDATA%\Beet64\Saved\SaveGames`. The game keeps a previous save for recovery. **Erase progress** replaces both copies.

## Build from source

The project targets **Unreal Engine 5.9** on Windows x64. Install Visual Studio 2022 with the C++ game development workload, MSVC v143 and a Windows SDK. Set `UE_59_ROOT` to the engine installation directory if the scripts cannot find it. The Unreal map, imported sounds, materials, paintings and game meshes are already included. Building the game does not require regenerating the art.

If Unreal reports a missing NETFXSDK for SwarmInterface, install the .NET Framework 4.6.2 SDK or run `.\Scripts\LocalNetFx.ps1`. That script downloads and verifies the Microsoft SDK archive and puts the required headers and libraries under `.tools/SDKs`. The build script detects them there.

Run from the project root in PowerShell. Build the editor target before packaging because the package script skips the editor rebuild. Python 3.10 or later is needed to create the ZIP.

```powershell
.\Scripts\Build.ps1 -Target Editor
.\Scripts\Build.ps1 -Target Package
python .\Scripts\Archive.py
python .\Scripts\SourceZip.py
```

Open [Beet64.uproject](Beet64.uproject) for the editor. The runtime constructs the castle and courses in the Orchard map when you press Play. The archive script verifies the files from Unreal's manifest, adds the controls, player guide and licenses, and tests `Builds/Beet64-Windows.zip`. The optional last command creates `Builds/Beet64-Source.zip` for another development machine. It includes the original music recordings when present.

## Check gameplay

The first two tests use Clang with C++20. The viewport checks use the editor target, an offscreen GPU window and an in-memory profile. They leave your save alone.

```powershell
.\Scripts\Test.ps1
.\Scripts\Pilgrimage.ps1 -Sweep
.\Scripts\Viewport.ps1 -Views Inputs,Pacing,Crossings,Benchmark
.\Scripts\Viewport.ps1 -Views Inputs -Width 3840 -Height 2160
```

* **Test** covers movement, castle locks, painting access, progression and touch contacts.
* **Pilgrimage** plays each course through simulated movement inputs, then tests its checkpoints. The sweep varies the starting tick across 721 timings per course. Use `-Course 8 -Trace` to inspect a single run.
* **Inputs** sends keyboard, mouse, gamepad and touch events through Unreal. It checks menus, abilities, simultaneous touches, prompt changes, focus loss and settings. Physical input hardware and vibration need a hands-on check.
* **Pacing** compares movement and camera travel at nine simulated frame rates from 30 to 240 Hz and checks the camera against a castle wall.
* **Crossings** starts by each painting with the required rescues, jumps into it, checks the live preview against the arrival camera and returns to the matching frame. **Benchmark** runs the first trip from the courtyard at real speed.

## Art and recordings

The Bloodshot sources are [nursery.blood](Art/nursery.blood) for the beet body, seed, bell, pot, hive and cap, and [sprouts.blood](Art/sprouts.blood) for 11 effects. To regenerate them, use the tested [Bloodshot revision](https://github.com/anomalyco/bloodshot/tree/c3226e3b375bb0b9acabe508093c81f6b97066c8) with Blood 0.0.23, Clang, Git for Windows and the [Windows prerequisites](https://github.com/anomalyco/bloodshot/blob/c3226e3b375bb0b9acabe508093c81f6b97066c8/docs/setup.md).

```powershell
git -c core.autocrlf=false clone https://github.com/anomalyco/bloodshot.git .tools/bloodshot
git -C .tools/bloodshot checkout c3226e3b375bb0b9acabe508093c81f6b97066c8
.\.tools\bloodshot\scripts\windows-setup.ps1
.\Scripts\Bloodshot.ps1
```

The last command compares the generated meshes to the game data and writes WAV effects to `.tools/bloodshot/target`. Use `-UpdateMeshes` to replace the GLB and runtime meshes after editing. The original music loops are included in the Unreal audio assets.

To make the 1080p60 gameplay reel, run `.\Scripts\Record.ps1` after building the editor. It replays recorded inputs, shows all three control layouts, logs sound events and mixes the exported game audio. In Moonglow Marsh and Coral Cove the replay drives the touchscreen controls with simulated finger positions. It requires Clang, Python with NumPy and SciPy, FFmpeg with libx264, FFprobe and 32 GB of temporary storage. Output goes to `Builds/Beet64-Gameplay.mp4`.

## Website

[The game website](https://nearbycoder.github.io/beet-64/) uses the in-game fonts and button atlas. Its gallery lists the rescues, seeds, checkpoints and guardians in all 24 worlds. The captioned 720p video loads when you select **Watch trailer**. You can also download the [1080p60 recording](https://github.com/nearbycoder/beet-64/releases/latest/download/Beet64-Gameplay.mp4).

Edit the site in `docs` on `main` and open `docs/index.html` to preview it. GitHub Pages serves the root of the `gh-pages` branch. To publish a site update after committing and pushing it on `main`, run the following command from the repository root.

```sh
git subtree push --prefix=docs origin gh-pages
```

Created in [T3 Code](https://t3.codes). [Bloodshot license](Art/Licenses/Bloodshot-MIT.txt) · [Fredoka license](Art/Fonts/fredoka-OFL.txt) · [Titan One license](Art/Fonts/titanone-OFL.txt)
