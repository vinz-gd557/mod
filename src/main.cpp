#include <Geode/Geode.hpp>
#include "Globals.hpp"

using namespace geode::prelude;

// Restore persisted cheat settings on load.
$on_mod(Loaded) {
    globals::noclipEnabled    = Mod::get()->getSavedValue<bool>("noclip-enabled", false);
    globals::speedhackEnabled = Mod::get()->getSavedValue<bool>("speedhack-enabled", false);
    globals::speedMultiplier  = Mod::get()->getSavedValue<float>("speed-multiplier", 1.5f);

    log::info("ModMenu loaded. noclip={}, speedhack={}, mult={}",
        globals::noclipEnabled, globals::speedhackEnabled, globals::speedMultiplier);
}
