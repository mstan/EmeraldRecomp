# emerald_it — Pokémon Smeraldo (Italian, BPEI)

Mapping files only; **not yet wired into CMake / release.json** (the variant
switch is a follow-up).

- ROM sha1 `1692db322400c3141c5de2db38469913ceb1f4d4` (pokeemerald `rom_it.sha1`).
- `symbols/` — importer output from pret/pokeemerald branch `multi-language`
  (`LANGUAGE=ITALIAN`), rev in `symbols/pokeemerald_revision.txt`. The build
  reproduced the sha1 above before import. Note the `third_party/pokeemerald`
  submodule pin is the USA-only revision; it needs to move (or a second pin be
  added) for `tools/decomp/import-symbols.sh` to regenerate these.
- `symbols/BPEI_reviewed_seeds.toml` — PORTED from the USA seeds by
  function name + offset (all containing functions have identical size in both
  builds). Unvalidated: re-review against an Italian dispatch-miss log.
- `game.toml` — derived from `../emerald/game.toml` with ROM addresses remapped
  by name. `debug_port` 19893 and window title are placeholders chosen here.
- `config/address_map.tsv` — USA→IT address map for every hard-coded address in
  `src/` (`tools/decomp/map_addresses.py`). Most EWRAM/IWRAM addresses are
  unchanged; ROM addresses shift. Rows marked `ambiguous` matched duplicate
  static names by occurrence order; `missing` is a runtime stack buffer.
  `src/touch/emerald_guest.h`, `src/gen3_profile.cpp` and
  `src/emerald_ram_dispatch.h` still hard-code USA addresses.
