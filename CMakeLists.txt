cmake_minimum_required(VERSION 3.20)
project(EmeraldRecomp VERSION 0.1.8 LANGUAGES C CXX)
set(GBARECOMP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/gbarecomp" CACHE PATH "Shared engine")
include("${GBARECOMP_ROOT}/cmake/GbaGame.cmake")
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
    SOURCES src/main.cpp src/emerald_extended_view.cpp src/emerald_object_view.cpp
        src/mods/emerald_adaptive_view_plugin.cpp src/emerald_ui_view.cpp
        src/mods/emerald_absolute_rtc_plugin.cpp src/touch/emerald_scene.cpp
        src/touch/emerald_touch.cpp src/touch/emerald_touch_menus.cpp
        src/touch/emerald_touch_battle.cpp src/touch/emerald_touch_field.cpp)
