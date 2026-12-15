#include "game_entry.h"
#include "emerald_variant.h"
#include "runtime_arm.h"
#include "emerald_ram_dispatch.h"
#include "field_view.h"
#include "touch/emerald_touch.h"
#if defined(GBAGAME_NETPLAY)
#include "multiplayer_launch.h"
#include "gba_netplay_build_identity.h"
#include "emerald_multiplayer.h"
#endif

namespace {
void configure(gbarecomp::RunOptions& opts, bool mobile) {
    g_runtime_ram_dispatch_hook = &emerald::ram_dispatch;

    // Built-in defaults so a standalone <Variant>Recomp.exe ships without
    // a sibling game.toml. The asset picker still validates against these
    // values; CLI / TOML can override.
    opts.bios_free_supported = true;
    opts.launcher_game_version = GBARECOMP_GAME_VERSION;
#if defined(GBAGAME_NETPLAY)
    opts.netplay=gbarecomp::make_gba_netplay_launch("emerald-usa",GBARECOMP_NETPLAY_BUILD_ID,
        "a9dec84dfe7f62ab2220bafaef7479da0929d066ece16a6885f6226db19085af",emerald::setup_link_instance);
    opts.netplay->supported_media=(1u<<static_cast<unsigned>(gbarecomp::GbaLinkMedium::Cable))|
        (1u<<static_cast<unsigned>(gbarecomp::GbaLinkMedium::Wireless));
    opts.netplay->view_policy = {true, true, gen3::install_netplay_view,
        gen3::update_extended_view, gen3::reset_extended_view};
#endif
    opts.builtin_game_name = GBARECOMP_BUILTIN_NAME;
    opts.builtin_rom_sha1  = (sizeof(GBARECOMP_BUILTIN_SHA1) > 1)
                                 ? GBARECOMP_BUILTIN_SHA1
                                 : nullptr;
    // CRC32 of the pinned ROM (same dump the SHA-1 gates on); the
    // launcher's GAME card uses it for its "ROM verified" check.
    opts.builtin_rom_crc32 = GBARECOMP_BUILTIN_CRC32;
    opts.mod_game_id       = EMERALD_MOD_GAME_ID;
    gen3::configure_view(opts, gen3::game_profile());
    opts.launcher_region   = (sizeof(GBARECOMP_BUILTIN_REGION) > 1)
                                 ? GBARECOMP_BUILTIN_REGION
                                 : nullptr;
    opts.launcher_boxart = (sizeof(GBARECOMP_BOXART) > 1)
                               ? GBARECOMP_BOXART
                               : nullptr;
    opts.launcher_game_config = GBARECOMP_DEFAULT_GAME_CONFIG;  // prefill ROM/BIOS
    // Touch-first controls (inert without touches): gestures become verified
    // key presses; host chrome draws trails and the battle panel.
    opts.input_frame = emerald::touch::input_frame;
    opts.touch_gesture_claims = emerald::touch::kGestureClaims;
    opts.host_overlay = emerald::touch::host_overlay;
    opts.tcp_command = emerald::touch::tcp_command;
    opts.diagnostics_snapshot = emerald::touch::diagnostics_snapshot;
    opts.presentation_request = emerald::touch::presentation_request;
    emerald::touch::set_mobile(mobile);
    if (mobile) {
        // Phones and tablets: follow the sensor with live re-layout, keep a
        // physical pixel size so tablets reveal more world, resume after the
        // OS kills a backgrounded session, and use the touch-first settings.
        opts.orientation = gbarecomp::RunOptions::Orientation::Any;
        opts.resize_view_sizing = gbarecomp::RunOptions::ViewSizing::Density;
        opts.resume_suspend_state_on_launch = true;
        opts.ui_touch_friendly = true;
        opts.touch_pad_default = 0;
        opts.launcher_native_save_managed_externally = true;
    }
}

} // namespace

namespace gbarecomp {
GameEntry game_entry() { return {configure, nullptr}; }
}
