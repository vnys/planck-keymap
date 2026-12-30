# Planck keymap

My QMK keymap for a Planck rev7 (hot-swap, 2x2u) with the macOS 'Norwegian' input source.
Home row mods, chords, a typography layer (« » “ ” ‘ ’ – …), Caps Word, app-switcher and screenshot keys.

![Layers and chords](cheat-sheet.png)

- `keymap/` – `keymap.c`, `config.h`, `rules.mk` and a short key reference (`readme.md`)
- `cheat-sheet.png` – the layers and chords on one page
- `build.sh` – clones QMK if needed, copies the keymap in and builds it

```sh
bash build.sh          # compile
bash build.sh flash    # compile and flash
```

To enter the bootloader: hold Space, then the left thumb key (Num), then tap Q.
A fresh machine needs the Arm toolchain (`gcc-arm-none-eabi`) and `dfu-util`; `qmk setup` installs both.
