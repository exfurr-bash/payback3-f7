# Payback 3 · F7 Mod Menu

**English** · [Português (Brasil)](README.pt-BR.md)

Set the weather and time of day, start a tornado, adjust player and vehicle settings, and assign shortcuts during local play. Four optional graphics profiles add noise reduction, softer shadows and sharper reflections.

Press **F7** during a local game to open the menu. English is the default. To switch languages, select **F7 → Language / Idioma → Português (Brasil)**. The menu saves your choice in `PB3-F7.ini` and shares it across graphics profiles. The launchers read it the next time you start the game.

This independent mod targets the Windows x64 port of Payback 3. **You need your own copy of the game.** The repository contains the mod source, build tools, Wine launchers, tests and guides. It excludes game binaries, assets, saves and backups.

## Install on Linux x64

1. Close the game and back up `game-data`. Keep the game outside this repository. To upgrade, move previous F7 executables and launcher scripts, including `salvar.py` and `pb3_i18n.py` if present, into a separate folder. Keep your original game files, `PB3-F7.ini` and `Backups F7` in place.
2. Install Python 3.9 or newer, Clang with Windows x64 target support, Bash and Wine. The graphics profiles also require `spirv-dis`, `spirv-as` and `spirv-val` from SPIRV-Tools.
3. From the repository root, set `GAME` to the folder containing `Payback 3.exe`, `libpayback3.so` and `assets`. Choose one installation command.

```bash
GAME="/path/to/Payback 3 - 1.4 Beta"

# F7 with the original graphics
python3 -B install.py "$GAME"

# F7 with all four graphics profiles
python3 -B install.py "$GAME" --graphics
```

The installer checks the executable and library hashes, builds F7 locally and writes new files next to the game. It recognizes 1.4 Beta, 1.3 Beta, 1.2.1 Beta and the original build listed in [Menu/build.py](Menu/build.py). You only need one installation. If an output file differs, the installer stops before writing any files. Move the conflicting file aside and try again.

## Version 1.4 Beta

Extract the full 1.4 package into its own folder. Keep your previous installation as a backup. To continue a campaign, close both versions and copy your saves, `game-data/Payback.ini`, `game-data/pc-controls.ini` and `PB3-F7.ini` into the corresponding locations. Keep the new game's executable, cache and assets. Build the five F7 executables from the 1.4 base with `--graphics`.

F7 preserves the 1.4 mouse input between frames, the new driving controls and all six cloud shaders. Manual scene scaling, vehicle camera controls and local PNG photos work on both 1.3 and 1.4. Both use the port's native saves. Only 1.2.1 needs the bundled memory stream fix.

**Gamepad support in 1.4** works across all five F7 executables with one XInput controller. Tap **Back / View** to open F7 and choose **Gamepad** for sensitivity and inversion. See the [controls and dead zones](docs/menu.md#gamepad-on-14-beta).

## Play

Run one launcher at a time. Add `--debug` to see diagnostic output in the terminal and save it to a log.

```bash
"$GAME/Play with F7.sh"
"$GAME/Play with graphics.sh"
"$GAME/Play with graphics.sh" --quality
"$GAME/Play Realistic.sh" --debug
"$GAME/Play Realistic+.sh" --debug
```

| Default shortcut | Action |
| --- | --- |
| F7 | Open the menu |
| Shift + F7 | Cycle through weather presets |
| Ctrl + F7 | Restore natural weather and time |
| Ctrl + F8 | Heal or repair |
| Ctrl + F9 | Brake |

**Infinite coins** starts enabled and uses the game's native unlimited mode during local play. This also suspends timed ad breaks. Uncheck it to return to your profile's balance. Local purchases can still change your progress. Gameplay changes are suspended in online rooms.

The launchers keep up to five distinct save backups in `Backups F7`. Opening an executable directly skips the backup. Open `Payback 3.exe` to play without F7. The original Portuguese launcher names and flags still work. Set `PB3_LANG=pt-BR` or `PB3_LANG=en` to override the language of terminal tools independently of the in-game preference.

- [Menu reference, shortcuts and save recovery](docs/menu.md)
- [Balanced, Quality, Realistic and Realistic+ graphics profiles](docs/graphics.md)
- [Standalone compatibility fix for 1.2.1 Beta](docs/compatibility.md)

## Test and verify

The first command uses GCC and Python to check temporary streams, backups and both sets of launchers with simulated Wine. The second adds integration tests using your game files. The third rebuilds and compares the installed files without writing to the game directory. Omit `--graphics` to check the basic installation.

```bash
sh test.sh
sh test.sh "$GAME"
python3 -B install.py "$GAME" --graphics --verify
python3 -B -m Graphics.test_sampling "$GAME"
```

The last command checks temporal filtering in all four profiles and verifies the Realistic+ ray count, sample normalization and shadow filtering.

The integration tests run on Linux x64. They exercise local game routines with simulated window, input and entity data. Check animation, physics and performance in a live game. Different compiler and SPIRV-Tools versions can produce different files.

## Repository layout

| Directory | Contents |
| --- | --- |
| [Menu](Menu/) | F7 source, build scripts, Wine launcher and save backups |
| [Menu/tests](Menu/tests/) | Integration harness, backup checks and simulated launches |
| [Graphics](Graphics/) | Shader adjustments and profile generator |
| [Compat](Compat/) | Standalone compatibility tool for 1.2.1 Beta |
| [docs](docs/) | English guides and Brazilian Portuguese translations |

Use `install.py` and `test.sh` for the English commands. The Portuguese entry points `instalar.py` and `testar.sh` remain available. The installer keeps existing game-side filenames so older shortcuts and backups continue to work.

## Contributing

Keep game files out of Git. The graphics generator reads shader modules from your installation at build time. Generated executables contain parts of the game and must remain local. Remove personal paths, identifiers and save data from any diagnostic excerpts you share.
