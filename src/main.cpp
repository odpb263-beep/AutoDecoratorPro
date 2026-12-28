#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include "StyleMenu.hpp"

using namespace geode::prelude;

class $modify(AutoDecoratorEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto label = CCLabelBMFont::create("AUTO DECOR", "bigFont.fnt");

        auto button = CCMenuItemLabel::create(
            label,
            this,
            menu_selector(AutoDecoratorEditorUI::onAutoDecor)
        );

        button->setScale(0.55f);
        button->setPosition({winSize.width - 85.f, 55.f});

        auto menu = CCMenu::create(button, nullptr);
        menu->setPosition(CCPointZero);
        addChild(menu, 1000);

        return true;
    }

    void onAutoDecor(CCObject*) {
        auto popup = StyleMenu::create();

        if (popup)
            addChild(popup, 1001);
    }
};

$on_mod(Loaded) {
    log::info("AutoDecoratorPro loaded!");
}
