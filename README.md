# SADX Kill Planes Toggle

A mod for Sonic Adventure DX PC (2004) that shows or hides kill planes (death planes) in game with a single key.
Visible kill planes are drawn in translucent red.

## Usage

1. Copy the contents of `mod/`, including the built `sadx-kill-planes.dll`, to `mods/sadx-kill-planes/` in your game folder.
2. Enable **Kill Planes Toggle** in SA Mod Manager.
3. Press **K** in a level to toggle the kill planes.

Requires the [SADX Mod Loader](https://github.com/X-Hax/sadx-mod-loader).

## Settings

| Setting | Default | Values |
| --- | --- | --- |
| Toggle key | K | A-Z, F1-F12, None |
| Toggle controller button | None | D-Pad, C, D, Z |
| Show kill planes at startup | Off | |
| Show ON/OFF message | On | |

## Compatibility

- Works with or without [SADX Debug Mode](https://gitlab.com/PiKeyAr/sadx-debug-mode), in any load order. When Debug Mode is enabled, this mod uses its kill plane flag and renderer. Debug Mode already uses the C and Z buttons.
- If you use a trainer that also controls kill planes, leave its option off.

## Building

Requires the Visual Studio 2022 Build Tools (C++ x86) and the SADX Mod Loader headers:

```bat
git clone https://github.com/X-Hax/sadx-mod-loader
build.bat sadx-mod-loader\SADXModLoader\include
```

The DLL is written to `mod/`. If Visual Studio is installed elsewhere, edit the `vcvars32.bat` path in `build.bat`.

## Status

The toggle logic was tested outside the game, against a simulation of the game's memory. In-game rendering has not been confirmed yet.

## Credits

- [PkR](https://gitlab.com/PiKeyAr): the kill plane rendering code and hook addresses come from SADX Debug Mode.
- [X-Hax](https://github.com/X-Hax): SADX Mod Loader.
- Written with the help of Claude Code.
