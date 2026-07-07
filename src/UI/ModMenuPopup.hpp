#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>

using namespace geode::prelude;

class ModMenuPopup : public geode::Popup<> {
protected:
    CCMenu* m_sidebar = nullptr;

    CCNode* m_playerTab = nullptr;
    CCNode* m_levelTab = nullptr;
    CCNode* m_cosmeticTab = nullptr;
    CCNode* m_botTab = nullptr;

    CCLabelBMFont* m_speedLabel = nullptr;
    CCLabelBMFont* m_botStatusLabel = nullptr;

    bool setup() override;

    CCNode* createPlayerTab();
    CCNode* createLevelTab();
    CCNode* createCosmeticTab();
    CCNode* createBotTab();

    void showTab(int index);

    void onTabButton(CCObject* sender);
    void onNoclipToggle(CCObject* sender);
    void onSpeedhackEnableToggle(CCObject* sender);
    void onSpeedAdjust(CCObject* sender);

    void onBotRecord(CCObject* sender);
    void onBotStopRecord(CCObject* sender);
    void onBotPlay(CCObject* sender);
    void onBotStopPlay(CCObject* sender);
    void onBotSave(CCObject* sender);
    void onBotLoad(CCObject* sender);

    void updateBotStatus();

public:
    static ModMenuPopup* create();
    static void toggle();
    static ModMenuPopup* s_instance;

    void onClose(CCObject* sender) override;
};
