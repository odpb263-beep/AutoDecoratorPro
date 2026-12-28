#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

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
        button->setPosition(CCPoint(winSize.width - 85.f, 55.f));

        auto menu = CCMenu::create(button, nullptr);
        menu->setPosition(CCPointZero);
        this->addChild(menu, 1000);

        return true;
    }

    void onAutoDecor(CCObject*) {
        auto style = Mod::get()->getSettingValue<int64_t>("style");
        auto intensity = Mod::get()->getSettingValue<double>("intensity");

        std::string message =
            "Selected preset: " + std::to_string(style + 1) +
            " / 31\nIntensity: " + std::to_string(intensity) +
            "\n\nDecoration engine is being developed.";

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
