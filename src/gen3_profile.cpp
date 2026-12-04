#include "profile.h"

namespace gen3 {
const Profile& game_profile() {
    // USA layout, guarded by the cartridge identity in variants/emerald/game.toml.
    static constexpr Profile profile{
        .name = "emerald",
        .map_layout = {},
        .main = 0x030022C0,
        .overworld = 0x08085E5C,
        .map_header = 0x02037318,
        .backup_map = 0x03005DC0,
        .save_block = 0x03005D8C,
        .camera = 0x03000E20,
        .map_groups = 0x08486578,
        .indirect_save = true,
        .objects = 0x02037350,
        .sprites = 0x02020630,
        .offset_x = 0x02021BBC,
        .offset_y = 0x02021BBE,
        .windows = 0x02020004,
        .doors = 0x08497174,
        .door_count = 54,
        .graphics = 0x08505620,
        .facing = 0x085055CD,
        .face_anims = 0x0850DACC,
        .priorities = 0x0850E634,
        .palette_sets = 0x0850BDE8,
        .reflection_type = 0,
        .special_palette = 0x020375B6,
        .graphics_count = 239,
        .movement_count = 81,
        .templates_offset = 0xC70,
        .flags_offset = 0x1270,
        .vars_offset = 0x139C,
        .flag_count = 0x960,
        .special_flags = 0x020375FC,
        .standard_frame = 0,
        .dialogue_frame = 0,
        .cursor_sprites = 0,
        .excluded_graphics = {69, 0xFFFF, 0xFFFF},
        .door_wide_type = 2,
        .weather = {0x02038454, 0x6D0, 0x6D2, 0xA0, 6, 20},
        .mod_package = "pokemon-emerald.enhancement.widescreen",
        .activation_plugins = {"pokemon-emerald.widescreen", "pokemon-emerald.widescreen.v2"},
    };
    return profile;
}
} // namespace gen3
