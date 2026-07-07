#include "ReplayBot.hpp"
#include <Geode/modify/PlayLayer.hpp>
#include <fstream>
#include <filesystem>
#include <cstdint>

using namespace geode::prelude;

ReplayBot& ReplayBot::get() {
    static ReplayBot instance;
    return instance;
}

void ReplayBot::startRecording() {
    m_actions.clear();
    m_frame = 0;
    m_recording = true;
    m_playing = false;
}

void ReplayBot::stopRecording() {
    m_recording = false;
}

void ReplayBot::startPlayback() {
    if (m_actions.empty()) return;
    m_playbackIndex = 0;
    m_frame = 0;
    m_playing = true;
    m_recording = false;
}

void ReplayBot::stopPlayback() {
    m_playing = false;
}

void ReplayBot::resetFrame() {
    m_frame = 0;
    if (m_playing) {
        m_playbackIndex = 0;
    }
}

void ReplayBot::recordInput(bool player2, int button, bool down) {
    if (!m_recording) return;
    m_actions.push_back(BotAction{ m_frame, button, player2, down });
}

void ReplayBot::onFrame() {
    if (m_recording || m_playing) {
        m_frame++;
    }

    if (!m_playing) return;

    auto pl = GameManager::sharedState()->getPlayLayer();
    if (!pl) return;

    // Fire every action whose recorded frame has now been reached.
    while (m_playbackIndex < m_actions.size() && m_actions[m_playbackIndex].frame <= m_frame) {
        auto const& action = m_actions[m_playbackIndex];
        auto player = action.player2 ? pl->m_player2 : pl->m_player1;

        if (player) {
            m_applyingPlayback = true;
            auto btn = static_cast<PlayerButton>(action.button);
            if (action.down) {
                player->pushButton(btn);
            } else {
                player->releaseButton(btn);
            }
            m_applyingPlayback = false;
        }

        m_playbackIndex++;
    }

    if (m_playbackIndex >= m_actions.size()) {
        m_playing = false;
    }
}

bool ReplayBot::saveToFile(std::string const& filename) {
    auto dir = Mod::get()->getSaveDir();
    std::error_code ec;
    std::filesystem::create_directories(dir, ec);

    auto path = dir / filename;
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) return false;

    uint32_t count = static_cast<uint32_t>(m_actions.size());
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));

    for (auto const& a : m_actions) {
        out.write(reinterpret_cast<const char*>(&a.frame), sizeof(a.frame));
        out.write(reinterpret_cast<const char*>(&a.button), sizeof(a.button));
        out.write(reinterpret_cast<const char*>(&a.player2), sizeof(a.player2));
        out.write(reinterpret_cast<const char*>(&a.down), sizeof(a.down));
    }

    return out.good();
}

bool ReplayBot::loadFromFile(std::string const& filename) {
    auto dir = Mod::get()->getSaveDir();
    auto path = dir / filename;

    std::ifstream in(path, std::ios::binary);
    if (!in.is_open()) return false;

    uint32_t count = 0;
    in.read(reinterpret_cast<char*>(&count), sizeof(count));
    if (!in) return false;

    std::vector<BotAction> loaded;
    loaded.reserve(count);

    for (uint32_t i = 0; i < count; i++) {
        BotAction a{};
        in.read(reinterpret_cast<char*>(&a.frame), sizeof(a.frame));
        in.read(reinterpret_cast<char*>(&a.button), sizeof(a.button));
        in.read(reinterpret_cast<char*>(&a.player2), sizeof(a.player2));
        in.read(reinterpret_cast<char*>(&a.down), sizeof(a.down));
        if (!in) return false;
        loaded.push_back(a);
    }

    m_actions = std::move(loaded);
    m_playbackIndex = 0;
    m_frame = 0;
    m_playing = false;
    m_recording = false;
    return true;
}
