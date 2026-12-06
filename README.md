# Housing Exchange

[Читать по-русски](README.ru.md)

Housing Exchange adds two move-in buttons to the native residence toolbar in Workers & Resources: Soviet Republic. Open the destination residence and select a source house, or relocate from randomly chosen residences. Hover over a source to preview how many citizens and households would move and how many flats they would need. Esc cancels source selection. The game puts buttons that spill out of the row in its toolbar overflow.

With Panel Foundry 0.4.3 or later, the move-in buttons use the stock relocation artwork with upward chevrons. Housing Exchange assembles the icons from the textures in your game installation. When [Republic UI](https://steamcommunity.com/sharedfiles/filedetails/?id=3851990205) is active, Housing Exchange registers both move-in buttons directly in the Republic UI building inspector ribbon.

Each move takes up to 10 citizens by default, including children. Households move together. If you use The Republic Ledger, open **Mods → Housing Exchange → Settings** to change the limit. You can also set `batch_limit` in the `[relocation]` section of `tesmioloader/plugins/resident_relocation.ini`.

## Install

Use the 64-bit Steam build of the game **1.2.0.9**, TesmioLoader **0.4.6**, and Panel Foundry. Subscribe to Housing Exchange and Panel Foundry, start the game through TesmioLauncher, and enable both plugins. Remove any manually copied DLL if switching to Workshop.

- [Housing Exchange on Steam Workshop](https://steamcommunity.com/sharedfiles/filedetails/?id=3848400174)
- [Panel Foundry](https://github.com/MangoTCF/panel-foundry)
- [TesmioLoader](https://steamcommunity.com/sharedfiles/filedetails/?id=3773169177)
- [The Republic Ledger](https://github.com/MangoTCF/republic-ledger)

## Build

Clone [Panel Foundry](https://github.com/MangoTCF/panel-foundry) alongside this repository or set `PANEL_FOUNDRY_DIR` to its checkout. Use Panel Foundry 0.4.3 or later, Python 3 with pefile and Capstone, and LLVM including Clang, lld-link and llvm-dlltool.

```sh
./build.sh /path/to/SovietRepublic
./package.sh
```

For a manual install, copy `build/resident_relocation.dll` into `tesmioloader/plugins/`. The two PNGs in `assets/` are fallback icons. Copy them into `tesmioloader/plugins/editor/` to use them with an older Panel Foundry.

The optional settings interface is vendored from [The Republic Ledger](https://github.com/MangoTCF/republic-ledger/blob/main/mod_metadata.h).

Licensed under [GPL-3.0](LICENSE).
