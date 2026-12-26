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
gbarecomp_add_game(${_target} ${_netplay}
    CONFIG variants/emerald/game.toml DEBUG_PORT 19892 WINDOW_TITLE "EmeraldRecomp"
    CONFIG_OVERLAYS variants/emerald/symbols/BPEE_symbols.toml variants/emerald/symbols/BPEE_reviewed_seeds.toml
    SYMBOLS variants/emerald/symbols/imported_symbols.tsv
    DATA_SYMBOLS variants/emerald/symbols/imported_data_symbols.tsv
    BOXART variants/emerald/launcher/boxart.tga STACK 268435456
    DEFINITIONS "GBARECOMP_BUILTIN_NAME=\"Pokemon Emerald (USA)\""
        "GBARECOMP_BUILTIN_SHA1=\"f3ae088181bf583e55daf962a92bb46f4f1d07b7\""
        GBARECOMP_BUILTIN_CRC32=0x1F1C08FB "GBARECOMP_BUILTIN_REGION=\"USA\""
        "GBARECOMP_BOXART=\"assets/img/boxart.tga\""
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
