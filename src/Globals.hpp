#pragma once
#include <Geode/Geode.hpp>

// Shared, mod-wide cheat state. Kept as plain inline globals for simplicity
// and fast access from hot hook paths (PlayLayer::update, PlayerObject::*).
namespace globals {
    inline bool  noclipEnabled     = false;
    inline bool  speedhackEnabled  = false;
    inline float speedMultiplier   = 1.5f;
}
