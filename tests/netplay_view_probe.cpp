#include "multiplayer_launch.h"
#include "field_view.h"
#include "emerald_multiplayer.h"

gbarecomp::GbaNetplayLaunch gba_view_probe_game() {
    gbarecomp::GbaNetplayLaunch game;
    game.program_id="emerald-usa-native-probe";
    game.setup_instance=emerald::setup_link_instance;
    game.view_policy={true,true,gen3::install_netplay_view,
        gen3::update_extended_view,gen3::reset_extended_view};
    return game;
}
