#include "FloatingButton.hpp"
#include "ModMenuPopup.hpp"

using namespace geode::prelude;

FloatingButton* FloatingButton::create() {
    auto ret = new FloatingButton();
    if (ret && ret->init()) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool FloatingButton::init() {
    if (!CCLayer::init()) return false;

    this->setContentSize({ 56.f, 56.f });
    this->setAnchorPoint({ 0.5f, 0.5f });
    this->ignoreAnchorPointForPosition(false);

    auto bg = CCScale9Sprite::create("GJ_button_01.png");
    bg->setContentSize({ 56.f, 56.f });
    bg->setPosition({ 28.f, 28.f });
    bg->setID("mm-fab-bg");
    this->addChild(bg);

    m_icon = CCSprite::createWithSpriteFrameName("edit_e_settingsBtn_001.png");
    if (!m_icon) {
        m_icon = CCSprite::create("GJ_button_01.png");
    }
    m_icon->setPosition({ 28.f, 28.f });
    m_icon->setScale(0.9f);
    m_icon->setID("mm-fab-icon");
    this->addChild(m_icon);

    auto winSize = CCDirector::sharedDirector()->getWinSize();
    this->setPosition({ winSize.width - 45.f, winSize.height * 0.5f });

    this->setTouchEnabled(true);
    this->setTouchMode(kCCTouchesOneByOne);

    return true;
}

void FloatingButton::registerWithTouchDispatcher() {
    CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -1000, true);
}

bool FloatingButton::ccTouchBegan(CCTouch* touch, CCEvent*) {
    auto local = this->convertTouchToNodeSpace(touch);
    auto size = this->getContentSize();
    CCRect rect(0.f, 0.f, size.width, size.height);
    if (!rect.containsPoint(local)) return false;

    m_dragging = true;
    m_moved = false;
    m_touchOffset = ccpSub(this->getPosition(), touch->getLocation());
    return true;
}

void FloatingButton::ccTouchMoved(CCTouch* touch, CCEvent*) {
    if (!m_dragging) return;

    auto newPos = ccpAdd(touch->getLocation(), m_touchOffset);
    auto delta = ccpSub(newPos, this->getPosition());
    if (std::fabs(delta.x) > 3.f || std::fabs(delta.y) > 3.f) {
        m_moved = true;
    }
    this->setPosition(newPos);
}

void FloatingButton::ccTouchEnded(CCTouch*, CCEvent*) {
    if (m_dragging && !m_moved) {
        this->onTap();
    }
    m_dragging = false;
    if (m_moved) {
        this->clampToScreen();
    }
}

void FloatingButton::clampToScreen() {
    auto winSize = CCDirector::sharedDirector()->getWinSize();
    auto size = this->getContentSize();
    auto pos = this->getPosition();

    float halfW = size.width * 0.5f;
    float halfH = size.height * 0.5f;

    pos.x = clampf(pos.x, halfW, winSize.width - halfW);
    pos.y = clampf(pos.y, halfH, winSize.height - halfH);

    this->setPosition(pos);
}

void FloatingButton::onTap() {
    ModMenuPopup::toggle();
}

// ---------------- FloatingButtonManager ----------------

FloatingButtonManager* FloatingButtonManager::get() {
    static FloatingButtonManager instance;
    return &instance;
}

void FloatingButtonManager::attachTo(cocos2d::CCLayer* layer) {
    if (!layer) return;

    if (!m_button) {
        m_button = FloatingButton::create();
        m_button->retain(); // keep it alive across scene transitions
    }

    auto keepPos = m_button->getPosition();

    if (m_button->getParent()) {
        m_button->removeFromParent();
    }

    layer->addChild(m_button, 1000);
    m_button->setPosition(keepPos);
    m_button->setVisible(true);
}

void FloatingButtonManager::hide() {
    if (m_button) {
        m_button->setVisible(false);
    }
}
