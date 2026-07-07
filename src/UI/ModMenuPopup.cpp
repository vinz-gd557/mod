#include "ModMenuPopup.hpp"
#include "../Globals.hpp"
#include "../Bot/ReplayBot.hpp"
#include <Geode/ui/Notification.hpp>

using namespace geode::prelude;

ModMenuPopup* ModMenuPopup::s_instance = nullptr;

ModMenuPopup* ModMenuPopup::create() {
    auto ret = new ModMenuPopup();
    if (ret && ret->initAnchored(420.f, 280.f)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

void ModMenuPopup::toggle() {
    if (s_instance) {
        s_instance->onClose(nullptr);
        return;
    }
    auto popup = ModMenuPopup::create();
    if (popup) {
        s_instance = popup;
        popup->show();
    }
}

void ModMenuPopup::onClose(CCObject* sender) {
    Popup<>::onClose(sender);
    s_instance = nullptr;
}

bool ModMenuPopup::setup() {
    this->setTitle("Mod Menu");

    auto size = m_mainLayer->getContentSize();

    // ---------------- Sidebar ----------------
    m_sidebar = CCMenu::create();
    m_sidebar->setContentSize({ 90.f, size.height - 50.f });
    m_sidebar->setPosition({ 55.f, size.height * 0.5f });
    m_sidebar->setLayout(
        ColumnLayout::create()
            ->setAxisReverse(true)
            ->setAutoScale(false)
            ->setGap(6.f)
    );

    auto makeSidebarBtn = [&](const char* text, int tag) {
        auto lbl = CCLabelBMFont::create(text, "bigFont.fnt");
        lbl->setScale(0.4f);

        auto bg = CCScale9Sprite::create("GJ_button_01.png");
        bg->setContentSize({ 80.f, 32.f });
        lbl->setPosition({ bg->getContentSize().width * 0.5f, bg->getContentSize().height * 0.5f });
        bg->addChild(lbl);

        auto btn = CCMenuItemSpriteExtra::create(bg, this, menu_selector(ModMenuPopup::onTabButton));
        btn->setTag(tag);
        m_sidebar->addChild(btn);
    };

    makeSidebarBtn("Player", 0);
    makeSidebarBtn("Level", 1);
    makeSidebarBtn("Cosmetic", 2);
    makeSidebarBtn("Bot Replay", 3);

    m_sidebar->updateLayout();
    m_mainLayer->addChild(m_sidebar);

    // ---------------- Tabs ----------------
    m_playerTab = createPlayerTab();
    m_levelTab = createLevelTab();
    m_cosmeticTab = createCosmeticTab();
    m_botTab = createBotTab();

    for (auto tab : { m_playerTab, m_levelTab, m_cosmeticTab, m_botTab }) {
        tab->setPosition({ size.width * 0.5f + 45.f, size.height * 0.5f });
        m_mainLayer->addChild(tab);
    }

    showTab(0);
    return true;
}

// ---------------- Player tab ----------------

CCNode* ModMenuPopup::createPlayerTab() {
    auto layer = CCNode::create();
    layer->setContentSize({ 220.f, 200.f });

    auto menu = CCMenu::create();
    menu->setContentSize(layer->getContentSize());
    menu->setPosition({ 0.f, 0.f });

    auto label = CCLabelBMFont::create("NoClip", "bigFont.fnt");
    label->setScale(0.55f);
    label->setAnchorPoint({ 0.f, 0.5f });
    label->setPosition({ -100.f, 70.f });
    menu->addChild(label);

    auto toggler = CCMenuItemToggler::createWithStandardSprites(
        this, menu_selector(ModMenuPopup::onNoclipToggle), 0.7f
    );
    toggler->toggle(globals::noclipEnabled);
    toggler->setPosition({ 90.f, 70.f });
    menu->addChild(toggler);

    layer->addChild(menu);
    return layer;
}

void ModMenuPopup::onNoclipToggle(CCObject* sender) {
    auto toggler = static_cast<CCMenuItemToggler*>(sender);
    bool newVal = !toggler->isToggled();
    toggler->toggle(newVal);
    globals::noclipEnabled = newVal;
    Mod::get()->setSavedValue("noclip-enabled", newVal);
}

// ---------------- Level tab ----------------

CCNode* ModMenuPopup::createLevelTab() {
    auto layer = CCNode::create();
    layer->setContentSize({ 220.f, 200.f });

    auto menu = CCMenu::create();
    menu->setContentSize(layer->getContentSize());
    menu->setPosition({ 0.f, 0.f });

    auto title = CCLabelBMFont::create("Speedhack", "bigFont.fnt");
    title->setScale(0.55f);
    title->setPosition({ 0.f, 75.f });
    menu->addChild(title);

    m_speedLabel = CCLabelBMFont::create("", "bigFont.fnt");
    m_speedLabel->setScale(0.6f);
    m_speedLabel->setPosition({ 0.f, 35.f });
    menu->addChild(m_speedLabel);

    auto minusSpr = CCSprite::createWithSpriteFrameName("edit_leftBtn_001.png");
    if (!minusSpr) minusSpr = CCSprite::create("GJ_button_01.png");
    minusSpr->setScale(0.9f);
    auto minusBtn = CCMenuItemSpriteExtra::create(minusSpr, this, menu_selector(ModMenuPopup::onSpeedAdjust));
    minusBtn->setTag(-1);
    minusBtn->setPosition({ -55.f, 0.f });
    menu->addChild(minusBtn);

    auto plusSpr = CCSprite::createWithSpriteFrameName("edit_rightBtn_001.png");
    if (!plusSpr) plusSpr = CCSprite::create("GJ_button_01.png");
    plusSpr->setScale(0.9f);
    auto plusBtn = CCMenuItemSpriteExtra::create(plusSpr, this, menu_selector(ModMenuPopup::onSpeedAdjust));
    plusBtn->setTag(1);
    plusBtn->setPosition({ 55.f, 0.f });
    menu->addChild(plusBtn);

    auto enableLabel = CCLabelBMFont::create("Enabled", "bigFont.fnt");
    enableLabel->setScale(0.45f);
    enableLabel->setAnchorPoint({ 0.f, 0.5f });
    enableLabel->setPosition({ -100.f, -55.f });
    menu->addChild(enableLabel);

    auto enableToggle = CCMenuItemToggler::createWithStandardSprites(
        this, menu_selector(ModMenuPopup::onSpeedhackEnableToggle), 0.7f
    );
    enableToggle->toggle(globals::speedhackEnabled);
    enableToggle->setPosition({ 90.f, -55.f });
    menu->addChild(enableToggle);

    layer->addChild(menu);

    m_speedLabel->setString(fmt::format("{:.2f}x", globals::speedMultiplier).c_str());
    return layer;
}

void ModMenuPopup::onSpeedhackEnableToggle(CCObject* sender) {
    auto toggler = static_cast<CCMenuItemToggler*>(sender);
    bool newVal = !toggler->isToggled();
    toggler->toggle(newVal);
    globals::speedhackEnabled = newVal;
    Mod::get()->setSavedValue("speedhack-enabled", newVal);
}

void ModMenuPopup::onSpeedAdjust(CCObject* sender) {
    auto item = static_cast<CCMenuItemSpriteExtra*>(sender);
    int dir = item->getTag();
    globals::speedMultiplier = clampf(globals::speedMultiplier + dir * 0.25f, 0.25f, 4.0f);
    if (m_speedLabel) {
        m_speedLabel->setString(fmt::format("{:.2f}x", globals::speedMultiplier).c_str());
    }
    Mod::get()->setSavedValue("speed-multiplier", globals::speedMultiplier);
}

// ---------------- Cosmetic tab ----------------

CCNode* ModMenuPopup::createCosmeticTab() {
    auto layer = CCNode::create();
    layer->setContentSize({ 220.f, 200.f });

    auto label = CCLabelBMFont::create("Cosmetic options\ncoming soon!", "bigFont.fnt");
    label->setScale(0.55f);
    label->setAlignment(kCCTextAlignmentCenter);
    label->setPosition({ 0.f, 0.f });
    layer->addChild(label);

    return layer;
}

// ---------------- Bot Replay tab ----------------

CCNode* ModMenuPopup::createBotTab() {
    auto layer = CCNode::create();
    layer->setContentSize({ 220.f, 200.f });

    auto menu = CCMenu::create();
    menu->setContentSize({ 220.f, 80.f });
    menu->setPosition({ 0.f, 45.f });
    menu->setLayout(RowLayout::create()->setGap(6.f)->setAutoScale(false));

    auto makeBtn = [&](const char* text, SEL_MenuHandler sel) -> CCMenuItemSpriteExtra* {
        auto lbl = CCLabelBMFont::create(text, "bigFont.fnt");
        lbl->setScale(0.35f);

        auto bg = CCScale9Sprite::create("GJ_button_01.png");
        bg->setContentSize({ 95.f, 30.f });
        lbl->setPosition({ bg->getContentSize().width * 0.5f, bg->getContentSize().height * 0.5f });
        bg->addChild(lbl);

        return CCMenuItemSpriteExtra::create(bg, this, sel);
    };

    auto recordBtn   = makeBtn("Record",     menu_selector(ModMenuPopup::onBotRecord));
    auto stopRecBtn  = makeBtn("Stop Rec",   menu_selector(ModMenuPopup::onBotStopRecord));
    auto playBtn     = makeBtn("Play",       menu_selector(ModMenuPopup::onBotPlay));
    auto stopPlayBtn = makeBtn("Stop Play",  menu_selector(ModMenuPopup::onBotStopPlay));
    auto saveBtn     = makeBtn("Save",       menu_selector(ModMenuPopup::onBotSave));
    auto loadBtn     = makeBtn("Load",       menu_selector(ModMenuPopup::onBotLoad));

    for (auto b : { recordBtn, stopRecBtn, playBtn, stopPlayBtn, saveBtn, loadBtn }) {
        menu->addChild(b);
    }
    menu->updateLayout();

    m_botStatusLabel = CCLabelBMFont::create("Idle - 0 actions", "bigFont.fnt");
    m_botStatusLabel->setScale(0.5f);
    m_botStatusLabel->setPosition({ 0.f, -55.f });

    layer->addChild(menu);
    layer->addChild(m_botStatusLabel);

    return layer;
}

void ModMenuPopup::onBotRecord(CCObject*) {
    ReplayBot::get().startRecording();
    updateBotStatus();
    Notification::create("Recording started", NotificationIcon::Info)->show();
}

void ModMenuPopup::onBotStopRecord(CCObject*) {
    ReplayBot::get().stopRecording();
    updateBotStatus();
    Notification::create("Recording stopped", NotificationIcon::Info)->show();
}

void ModMenuPopup::onBotPlay(CCObject*) {
    if (ReplayBot::get().getActionCount() == 0) {
        Notification::create("Nothing recorded yet", NotificationIcon::Warning)->show();
        return;
    }
    ReplayBot::get().startPlayback();
    updateBotStatus();
    Notification::create("Playback started", NotificationIcon::Info)->show();
}

void ModMenuPopup::onBotStopPlay(CCObject*) {
    ReplayBot::get().stopPlayback();
    updateBotStatus();
    Notification::create("Playback stopped", NotificationIcon::Info)->show();
}

void ModMenuPopup::onBotSave(CCObject*) {
    bool ok = ReplayBot::get().saveToFile("replay.bin");
    Notification::create(
        ok ? "Replay saved!" : "Failed to save replay",
        ok ? NotificationIcon::Success : NotificationIcon::Error
    )->show();
}

void ModMenuPopup::onBotLoad(CCObject*) {
    bool ok = ReplayBot::get().loadFromFile("replay.bin");
    updateBotStatus();
    Notification::create(
        ok ? "Replay loaded!" : "Failed to load replay",
        ok ? NotificationIcon::Success : NotificationIcon::Error
    )->show();
}

void ModMenuPopup::updateBotStatus() {
    if (!m_botStatusLabel) return;

    auto& bot = ReplayBot::get();
    std::string text;
    if (bot.isRecording()) {
        text = fmt::format("Recording... frame {}", bot.getFrame());
    } else if (bot.isPlaying()) {
        text = fmt::format("Playing... frame {}", bot.getFrame());
    } else {
        text = fmt::format("Idle - {} actions", bot.getActionCount());
    }
    m_botStatusLabel->setString(text.c_str());
}

// ---------------- Tab switching ----------------

void ModMenuPopup::showTab(int index) {
    m_playerTab->setVisible(index == 0);
    m_levelTab->setVisible(index == 1);
    m_cosmeticTab->setVisible(index == 2);
    m_botTab->setVisible(index == 3);
    if (index == 3) updateBotStatus();
}

void ModMenuPopup::onTabButton(CCObject* sender) {
    auto tag = static_cast<CCNode*>(sender)->getTag();
    showTab(tag);
}
