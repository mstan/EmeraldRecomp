// emerald_variant.h — compile-time selection of per-ROM guest addresses.
//
// One build recompiles exactly one ROM, so guest addresses that differ between
// the USA (BPEE) and Italian (BPEI) builds are picked at compile time:
//   EM_ADDR(usa_address, italian_address)
// EWRAM/IWRAM symbols are mostly identical across both builds and are written
// as plain constants; ROM addresses (and the few RAM symbols that moved) use
// EM_ADDR. The Italian values come from variants/emerald_it/config/address_map.tsv
// (tools/decomp/map_addresses.py), i.e. from symbol names only.
#pragma once

#ifdef EMERALD_VARIANT_ITA
#define EM_ADDR(usa, ita) (ita)
#define EMERALD_MOD_GAME_ID "pokemon-emerald-it"
#else
#define EM_ADDR(usa, ita) (usa)
#define EMERALD_MOD_GAME_ID "pokemon-emerald-us"
#endif
