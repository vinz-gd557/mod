#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/LevelSelectLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/CCScheduler.hpp>

#include "Globals.hpp"
#include "UI/FloatingButton.hpp"
#include "Bot/ReplayBot.hpp"

using namespace geode::prelude;

// ---------------- Floating button visibility ----------------

class $modify(MMMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        FloatingButtonManager::get()->attachTo(this);
        return true;
    }
};

class $modify(MMLevelInfoLayer, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;
        FloatingButtonManager::get()->attachTo(this);
        return true;
    }
};

class $modify(MMLevelSelectLayer, LevelSelectLayer) {
    bool init(int page) {
        if (!LevelSelectLayer::init(page)) return false;
        FloatingButtonManager::get()->attachTo(this);
        return true;
    }
};

// ---------------- PlayLayer: hide button, drive bot frames ----------------

class $modify(MMPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        FloatingButtonManager::get()->hide();
        return PlayLayer::init(level, useReplay, dontCreateObjects);
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        ReplayBot::get().resetFrame();
    }

    void update(float dt) {
        PlayLayer::update(dt);
        ReplayBot::get().onFrame();
    }

    // Swallow real user input while a recorded replay is being played back.
    void handleButton(bool down, int button, bool isPlayer1) {
        if (ReplayBot::get().isPlaying()) {
            return;
        }
        PlayLayer::handleButton(down, button, isPlayer1);
    }
};

// ---------------- PlayerObject: NoClip + input recording ----------------

class $modify(MMPlayerObject, PlayerObject) {
    void pushButton(PlayerButton button) {
        auto& bot = ReplayBot::get();
        if (bot.isRecording() && !bot.isApplyingPlayback()) {
            auto pl = GameManager::sharedState()->getPlayLayer();
            bool isP2 = pl && this == pl->m_player2;
            bot.recordInput(isP2, static_cast<int>(button), true);
        }
        PlayerObject::pushButton(button);
    }

    void releaseButton(PlayerButton button) {
        auto& bot = ReplayBot::get();
        if (bot.isRecording() && !bot.isApplyingPlayback()) {
            auto pl = GameManager::sharedState()->getPlayLayer();
            bool isP2 = pl && this == pl->m_player2;
            bot.recordInput(isP2, static_cast<int>(button), false);
        }
        PlayerObject::releaseButton(button);
    }

    void playerDestroyed(bool p0) {
        if (globals::noclipEnabled) {
            // Swallow the death entirely - the player passes through hazards.
            return;
        }
        PlayerObject::playerDestroyed(p0);
    }
};

// ---------------- Speedhack: scale the scheduler's dt while in a level ----------------

class $modify(MMScheduler, CCScheduler) {
    void update(float dt) {
        if (globals::speedhackEnabled) {
            auto pl = GameManager::sharedState()->getPlayLayer();
            if (pl) {
                dt *= globals::speedMultiplier;
            }
        }
        CCScheduler::update(dt);
    }
};
