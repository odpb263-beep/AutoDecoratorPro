#include "StyleMenu.hpp"

using namespace geode::prelude;

static const char* styleNames[31] = {
    "Neon", "Glow", "Fire", "Ice", "Nature",
    "Cyber", "Shadow", "Crystal", "Electric", "Dark",
    "Golden", "Space", "Rainbow", "Tech", "Magic",
    "Toxic", "Frost", "Lava", "Retro", "Future",
    "Galaxy", "Diamond", "Storm", "Void", "Royal",
    "Pixel", "Energy", "Dream", "Inferno", "Aqua",
    "Ultimate"
};

StyleMenu* StyleMenu::create() {
    auto ret = new StyleMenu();
    if (ret && ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool StyleMenu::init() {
    if (!CCLayer::init()) return false;

    m_style = static_cast<int>(
        Mod::get()->getSettingValue<int64_t>("style")
    );

    auto size = CCDirector::sharedDirector()->getWinSize();

    m_title = CCLabelBMFont::create("", "bigFont.fnt");
    m_title->setPosition({size.width / 2, size.height / 2 + 70});
    addChild(m_title);

    m_preview = CCLabelBMFont::create("", "bigFont.fnt");
    m_preview->setPosition({size.width / 2, size.height / 2 + 15});
    addChild(m_preview);

    auto left = CCMenuItemLabel::create(
        CCLabelBMFont::create("<", "bigFont.fnt"),
        this, menu_selector(StyleMenu::previous)
    );
    auto right = CCMenuItemLabel::create(
        CCLabelBMFont::create(">", "bigFont.fnt"),
        this, menu_selector(StyleMenu::next)
    );
    auto select = CCMenuItemLabel::create(
        CCLabelBMFont::create("SELECT", "bigFont.fnt"),
        this, menu_selector(StyleMenu::apply)
    );
    auto closeButton = CCMenuItemLabel::create(
        CCLabelBMFont::create("CLOSE", "bigFont.fnt"),
        this, menu_selector(StyleMenu::close)
    );

    left->setPosition({size.width / 2 - 90, size.height / 2 - 55});
    right->setPosition({size.width / 2 + 90, size.height / 2 - 55});
    select->setPosition({size.width / 2, size.height / 2 - 105});
    closeButton->setPosition({size.width / 2, size.height / 2 - 145});

    auto menu = CCMenu::create(left, right, select, closeButton, nullptr);
    menu->setPosition(CCPointZero);
    addChild(menu);

    updatePreview();
    return true;
}

void StyleMenu::updatePreview() {
    m_title->setString(
        fmt::format("STYLE {:02d} / 31", m_style + 1).c_str()
    );
    m_preview->setString(styleNames[m_style]);
}

void StyleMenu::previous(CCObject*) {
    m_style = (m_style + 30) % 31;
    updatePreview();
}

void StyleMenu::next(CCObject*) {
    m_style = (m_style + 1) % 31;
    updatePreview();
}

void StyleMenu::apply(CCObject*) {
    Mod::get()->setSettingValue<int64_t>("style", m_style);
    FLAlertLayer::create("AutoDecoratorPro", "Style selected!", "OK")->show();
}

void StyleMenu::close(CCObject*) {
    removeFromParent();
}
