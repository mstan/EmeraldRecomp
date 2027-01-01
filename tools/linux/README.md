# Pokémon Emerald - GBA static recompilation (Linux x86_64 AppImage) v@VERSION@

An optimized native port: the game's ARM7TDMI code is statically recompiled to
native code with the [gbarecomp](https://github.com/RetroPortingToolKit/gbarecomp) framework.

## You supply the ROM

The game ROM is not included. On first run the launcher asks for your
legally-obtained **Pokémon Emerald (USA)** ROM (`.gba`), SHA-1
`f3ae088181bf583e55daf962a92bb46f4f1d07b7`.

No GBA BIOS is needed to play. Only online play asks for one
(`gba_bios.bin`, 16 KiB).

The file picker uses zenity or kdialog (install one if the picker does not
appear), or pass the ROM once on the command line:

    ./EmeraldRecomp-emerald-linux-x64-v@VERSION@.AppImage --rom /path/emerald.gba

## Running

    chmod +x EmeraldRecomp-emerald-linux-x64-v@VERSION@.AppImage
    ./EmeraldRecomp-emerald-linux-x64-v@VERSION@.AppImage

It needs a system with glibc 2.35 or newer (Ubuntu 22.04, current SteamOS
and others). If the system cannot mount AppImages, add
`--appimage-extract-and-run`. Your settings and mod choices live in
`~/.local/share/EmeraldRecomp` (override with `EMERALDRECOMP_HOME`), and are
kept when you replace the AppImage with a newer one. The save is a `.sav` file
beside your ROM.

## Mods

Open **Mods** in the launcher. Everything there is optional and can be combined.

- **Pixel Smoothing**: smoother pixel edges with HQ2x, HQ3x, HQ4x, xBR or
  ScaleFX. Off by default.
- **Overworld Widescreen (Experimental)**: choose **Fit to window**, **16:9**,
  **21:9** or **32:9**. The overworld then fills landscape and portrait windows
  with extra scenery and live NPCs; battles keep their native 3:2 view.
