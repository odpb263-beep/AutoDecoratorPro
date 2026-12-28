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

    if (ret->init(360.f, 220.f)) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool StyleMenu::setup() {
    m_style = static_cast<int>(
        Mod::get()->getSettingValue<int64_t>("style")
    );

    m_title = CCLabelBMFont::create("", "bigFont.fnt");
    m_title->setPosition({180.f, 170.f});
    m_title->setScale(0.65f);
    addChild(m_title);

    m_preview = CCLabelBMFont::create("", "bigFont.fnt");
    m_preview->setPosition({180.f, 110.f});
    m_preview->setScale(0.8f);
    addChild(m_preview);

    auto left = CCMenuItemLabel::create(
        CCLabelBMFont::create("<", "bigFont.fnt"),
        this,
        menu_selector(StyleMenu::previous)
    );

    auto right = CCMenuItemLabel::create(
        CCLabelBMFont::create(">", "bigFont.fnt"),
        this,
        menu_selector(StyleMenu::next)
    );

    auto applyButton = CCMenuItemLabel::create(
        CCLabelBMFont::create("SELECT STYLE", "bigFont.fnt"),
        this,
        menu_selector(StyleMenu::apply)
    );

    left->setPosition({95.f, 55.f});
    right->setPosition({265.f, 55.f});
    applyButton->setPosition({180.f, 20.f});

    auto menu = CCMenu::create(left, right, applyButton, nullptr);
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

    FLAlertLayer::create(
        "AutoDecoratorPro",
        "Style selected!",
        "OK"
    )->show();
}
