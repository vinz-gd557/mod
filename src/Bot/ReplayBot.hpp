#pragma once
#include <Geode/Geode.hpp>
#include <vector>
#include <string>

using namespace geode::prelude;

// A single recorded input event: at what simulation frame, which button,
// for which player, and whether it was a press (down=true) or release.
struct BotAction {
    int  frame;
    int  button;   // matches PlayerButton enum values
    bool player2;
    bool down;
};

// Singleton frame-based input recorder/player, following the standard
// "record every pushButton/releaseButton call with the frame it happened on,
// then replay them at the same frame on the next attempt" bot pattern.
class ReplayBot {
protected:
    std::vector<BotAction> m_actions;
    bool   m_recording = false;
    bool   m_playing = false;
    bool   m_applyingPlayback = false;
    int    m_frame = 0;
    size_t m_playbackIndex = 0;

    ReplayBot() = default;

public:
    static ReplayBot& get();

    void startRecording();
    void stopRecording();
    void startPlayback();
    void stopPlayback();
    void resetFrame();

    // Called once per PlayLayer::update tick.
    void onFrame();

    // Called from PlayerObject::pushButton/releaseButton hooks.
    void recordInput(bool player2, int button, bool down);

    bool isRecording() const { return m_recording; }
    bool isPlaying() const { return m_playing; }
    bool isApplyingPlayback() const { return m_applyingPlayback; }
    int getFrame() const { return m_frame; }
    size_t getActionCount() const { return m_actions.size(); }

    bool saveToFile(std::string const& filename);
    bool loadFromFile(std::string const& filename);
};
