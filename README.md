<h1>Nightfire Recomp</h1>

A native Windows port of **007: Nightfire** for the original Xbox, made by static
recompilation with [xboxrecomp](https://github.com/sp00nznet/xboxrecomp). The game code is
translated to C and built on your own PC from your own disc. This is not an emulator.

**No game files are included.** You need your own copy of the game.

<h2>Project Goal</h2>

This project aims to recreate the experience of playing on the original hardware as closely as possible, while adding modern improvements. Dozens of side-by-side screenshot comparisons were used to check the recomp against the original.

**Note:** This project is still a work in progress. Despite all the effort put into accuracy, it's not perfect yet, and some differences in visuals or behavior are likely. Feedback and bug reports are very welcome!

<h2>Features</h2>

- Supports the PAL and US versions of the game
- Up to 4K resolution
- 16:9 widescreen and 21:9 ultrawide
- Optional 60 Hz for the PAL version
- Up to 16x anisotropic filtering
- FOV Slider
- Highly accurate to the original Xbox
- Colors matched to real PAL and NTSC consoles
- Full mouse and keyboard support with direct mouse look
- Controller support with custom button mapping
- Mouse cursor in all menus
- In-game settings in the main menu
- Key and button mapping in the pause menu
- Launcher for video settings and easy updates
- Easy-to-use installer that brings everything it needs
- Classic mode to play the game as it was on the console
- Split-Screen multiplayer
  
<h2>What you need</h2>

- Windows 10 or 11, 64-bit, and a DirectX 11 graphics card
- An extracted Xbox disc of 007: Nightfire, European (PAL) or North American (NTSC).
  [extract-xiso](https://github.com/xboxdev/extract-xiso) can extract it.
- About 5 GB of free disk space

<h2>Install</h2>

1. Download `Nightfire-Setup.exe` from the [Releases](../../releases) page.
2. Run it, choose the `default.xbe` of your extracted disc and a folder to install to
   (not inside Program Files).
3. Wait a few minutes. The setup builds the game on your PC. It brings everything it needs
   and installs nothing else.

When it is done, start the game with **Nightfire Launcher** on your desktop.

<h2>Play</h2>

The launcher has two modes:

- **Classic**: the game as on the console, with a controller only.
- **Enhanced**: adds mouse and keyboard, higher resolution, widescreen and other options.

In the game:

- **F11** or **Alt+Enter** switches between fullscreen and window.
- **F9** turns mouse and keyboard off and on, and frees the courser.

Your savegames are in `Documents\My Games\Nightfire Recomp`. Delete that folder to start the
game from the beginning.

<h2>Build from source</h2>

For developers. You need Visual Studio 2022 or newer with the C++ workload and CMake, and
Python 3.10+ with `py -3 -m pip install capstone pefile`.

1. Clone the repository with its submodule:
   `git clone --recursive https://github.com/stefredcore/Nightfire-Recomp.git`
2. Copy your extracted disc into a folder named `game` inside it (`game\default.xbe` must
   exist).
3. Double-click `build.bat` and wait until it says "Done".

The game is then in `build\Release`. Start it with `Nightfire Launcher.exe` in the project
folder.

<h2>Legal</h2>

This is an unofficial fan project. It is not affiliated with any publisher or studio. This
repository does not contain any game files.

The project's own code is under the [MIT License](LICENSE). The toolkit in
`external/xboxrecomp` has its own licenses.
