#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$0")"
mkdir -p build
panel="${PANEL_FOUNDRY_DIR:-../panel-foundry}"
if [[ ! -f "$panel/gui/toolbar_icon.h" ]]; then
    printf 'Point PANEL_FOUNDRY_DIR at a Panel Foundry 0.4.3 checkout.\n' >&2
    exit 1
fi
game_dir="${1:-${WRSR_GAME_DIR:-$HOME/.local/share/Steam/steamapps/common/SovietRepublic}}"
python3 "$panel/tools/extract_gui.py" --game "$game_dir" --header build/gui_profile.h --report build/gui_profile.json
llvm-dlltool -m i386:x86-64 -d kernel32.def -l build/kernel32.lib
llvm-dlltool -m i386:x86-64 -d gdiplus.def -l build/gdiplus.lib
flags=(--target=x86_64-pc-windows-msvc -std=c++17 -Ibuild -I"$panel" -O2 -Wall -Wextra -Werror
    -ffreestanding -fno-exceptions -fno-rtti -fno-stack-protector)
clang++ "${flags[@]}" -c resident_relocation.cpp -o build/resident_relocation.obj
clang++ "${flags[@]}" -c stock_icons.cpp -o build/stock_icons.obj
lld-link /dll /noentry /nodefaultlib /machine:x64 /out:build/resident_relocation.dll \
    build/resident_relocation.obj build/stock_icons.obj build/kernel32.lib build/gdiplus.lib
