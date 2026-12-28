#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(AutoDecoratorEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto label = CCLabelBMFont::create(
            "AUTO DECOR",
            "bigFont.fnt"
        );

        auto button = CCMenuItemLabel::create(
            label,
            this,
            menu_selector(AutoDecoratorEditorUI::onAutoDecor)
        );

        button->setScale(0.55f);
        button->setPosition(
            CCPoint(winSize.width - 85.f, 55.f)
        );

        auto menu = CCMenu::create(button, nullptr);
        menu->setPosition(CCPointZero);
        this->addChild(menu, 1000);

        log::info("AutoDecoratorPro: editor button created!");

        return true;
    }

    void onAutoDecor(CCObject*) {
        unsigned int count = m_selectedObjects
            ? m_selectedObjects->count()
            : 0;

        if (count == 0 && m_selectedObject)
            count = 1;

        std::string message;

        if (count == 0) {
            message = "Select objects in the editor first!";
        } else {
            message = "Selected objects: " + std::to_string(count)
                + "\nAuto-decoration engine is being developed.";
        }

        FLAlertLayer::create(
            "AutoDecoratorPro",
            message.c_str(),
            "OK"
        )->show();
    }
};

$on_mod(Loaded) {
    log::info("AutoDecoratorPro loaded!");
}
