cmake_minimum_required(VERSION 3.20)
project(EmeraldRecomp VERSION 0.2.0 LANGUAGES C CXX)
set(GBARECOMP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/gbarecomp" CACHE PATH "Shared engine")
include("${GBARECOMP_ROOT}/cmake/GbaGame.cmake")
set(GBARECOMP_ENABLE_PIXEL_FILTERS ON CACHE BOOL "Pixel Smoothing display mod")
if(NOT ANDROID)
    # The replaceable HQx library is a desktop file beside the game.
    set(GBARECOMP_ENABLE_HQ2X ON CACHE BOOL "HQ2x, HQ3x and HQ4x choices")
endif()
if(ANDROID)
    set(_target main)
    set(_netplay)
else()
    set(_target EmeraldRecomp)
    set(_netplay NETPLAY)
endif()
# Variant selection: one ROM per build (the recompiled code is per-ROM).
#   emerald    - Pokemon Emerald (USA, BPEE)       [default]
#   emerald_it - Pokemon Smeraldo (Italian, BPEI)
set(EMERALD_VARIANT "emerald" CACHE STRING "Game variant: emerald or emerald_it")
set_property(CACHE EMERALD_VARIANT PROPERTY STRINGS emerald emerald_it)
if(EMERALD_VARIANT STREQUAL "emerald")
    set(_game_code BPEE)
    set(_debug_port 19892)
    set(_window_title "EmeraldRecomp")
    set(_builtin_name "Pokemon Emerald (USA)")
    set(_builtin_sha1 "f3ae088181bf583e55daf962a92bb46f4f1d07b7")
    set(_builtin_crc32 0x1F1C08FB)
    set(_builtin_region "USA")
    set(_variant_defs)
elseif(EMERALD_VARIANT STREQUAL "emerald_it")
    set(_game_code BPEI)
    set(_debug_port 19893)
    set(_window_title "SmeraldoRecomp")
    set(_builtin_name "Pokemon Smeraldo (Italy)")
    set(_builtin_sha1 "1692db322400c3141c5de2db38469913ceb1f4d4")
    set(_builtin_crc32 0xA0AEC80A)
    set(_builtin_region "ITA")
    set(_variant_defs EMERALD_VARIANT_ITA=1)
else()
    message(FATAL_ERROR "EMERALD_VARIANT must be emerald or emerald_it (got '${EMERALD_VARIANT}')")
endif()
set(_vdir variants/${EMERALD_VARIANT})
gbarecomp_add_game(${_target} ${_netplay}
    CONFIG ${_vdir}/game.toml DEBUG_PORT ${_debug_port} WINDOW_TITLE "${_window_title}"
    CONFIG_OVERLAYS ${_vdir}/symbols/${_game_code}_symbols.toml ${_vdir}/symbols/${_game_code}_reviewed_seeds.toml
    SYMBOLS ${_vdir}/symbols/imported_symbols.tsv
    DATA_SYMBOLS ${_vdir}/symbols/imported_data_symbols.tsv
    BOXART variants/emerald/launcher/boxart.tga STACK 268435456
    DEFINITIONS "GBARECOMP_BUILTIN_NAME=\"${_builtin_name}\""
        "GBARECOMP_BUILTIN_SHA1=\"${_builtin_sha1}\""
        GBARECOMP_BUILTIN_CRC32=${_builtin_crc32} "GBARECOMP_BUILTIN_REGION=\"${_builtin_region}\""
        "GBARECOMP_BOXART=\"assets/img/boxart.tga\"" ${_variant_defs}
    SOURCES src/main.cpp
        src/mods/emerald_absolute_rtc_plugin.cpp src/touch/emerald_scene.cpp
        src/touch/emerald_touch.cpp src/touch/emerald_touch_menus.cpp
        src/touch/emerald_touch_battle.cpp src/touch/emerald_touch_field.cpp)

gbarecomp_target_pixel_smoothing(${_target}
    PACKAGE pokemon-emerald.enhancement.pixel-smoothing
    FEATURE pixel-smoothing
    PLUGIN pokemon-emerald.pixel-smoothing)

include("${GBARECOMP_ROOT}/cmake/GbaGen3View.cmake")
gbarecomp_target_gen3_view(${_target} PROFILE src/gen3_profile.cpp)
