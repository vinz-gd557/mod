#pragma once
#include <Geode/Geode.hpp>

using namespace geode::prelude;

// A draggable, circular floating action button.
// Tap (no significant movement) toggles the Mod Menu popup.
// Drag moves it anywhere on screen and clamps it to screen bounds on release.
class FloatingButton : public cocos2d::CCLayer {
protected:
    cocos2d::CCSprite* m_icon = nullptr;
    cocos2d::CCPoint   m_touchOffset;
    bool m_dragging = false;
    bool m_moved = false;

    bool init() override;
    void registerWithTouchDispatcher() override;

public:
    static FloatingButton* create();

    bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
    void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
    void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;

    void onTap();
    void clampToScreen();
};

// Owns a single persistent FloatingButton instance and re-parents it into
// whichever menu layer is currently active, hiding it while inside a level.
class FloatingButtonManager {
protected:
    FloatingButton* m_button = nullptr;

public:
    static FloatingButtonManager* get();

    void attachTo(cocos2d::CCLayer* layer);
    void hide();
};
