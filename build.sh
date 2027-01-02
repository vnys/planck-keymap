#!/usr/bin/env bash
# Build (or flash) the vnys keymap for the Planck rev7.
#   bash build.sh          compile only
#   bash build.sh flash    compile and flash (put the board in bootloader mode first)
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
QMK_HOME="${QMK_HOME:-$HOME/qmk_firmware}"
if [ ! -d "$QMK_HOME" ]; then
  git clone --depth 1 --recurse-submodules --shallow-submodules https://github.com/qmk/qmk_firmware.git "$QMK_HOME"
fi
dest="$QMK_HOME/keyboards/planck/rev7/keymaps/vnys"
mkdir -p "$dest"
cp "$here"/keymap/* "$dest/"
if command -v qmk >/dev/null 2>&1; then
  export QMK_HOME
  if [ "${1:-}" = "flash" ]; then
    qmk flash -kb planck/rev7 -km vnys
  else
    qmk compile -kb planck/rev7 -km vnys
  fi
else
  target="planck/rev7:vnys"
  [ "${1:-}" = "flash" ] && target="$target:flash"
  make -C "$QMK_HOME" "$target"
fi
