#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/binding/UndoObject.hpp>
#include <algorithm>
#include <string>

using namespace geode::prelude;

class $modify(AutoDecoratorEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto label = CCLabelBMFont::create("AUTO DECOR", "bigFont.fnt");
        auto button = CCMenuItemLabel::create(
            label, this,
            menu_selector(AutoDecoratorEditorUI::onAutoDecor)
        );

        button->setScale(0.55f);

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        button->setPosition({winSize.width - 85.f, 55.f});

        auto menu = CCMenu::create(button, nullptr);
        menu->setPosition(CCPointZero);
        this->addChild(menu, 1000);

        return true;
    }

    void onAutoDecor(CCObject*) {
        auto selected = getSelectedObjects();

        if (!selected || selected->count() == 0) {
            FLAlertLayer::create(
                "AutoDecoratorPro",
                "Select objects first!",
                "OK"
            )->show();
            return;
        }

        auto editor = LevelEditorLayer::get();
        if (!editor) return;

        auto intensity = Mod::get()->getSettingValue<double>("intensity");
        float scale = std::clamp(static_cast<float>(intensity), 0.2f, 2.0f);

        std::string data;

        for (auto obj : CCArrayExt<GameObject*>(selected)) {
            if (!obj) continue;

            auto pos = obj->getPosition();

            data += "1,503,2," + std::to_string(pos.x)
                + ",3," + std::to_string(pos.y)
                + ",32," + std::to_string(scale) + ";";
        }

        if (data.empty()) return;

        auto created = editor->createObjectsFromString(
            gd::string(data), true, true
        );

        if (!created || created->count() == 0) {
            FLAlertLayer::create(
                "AutoDecoratorPro",
                "Could not create decorations.",
                "OK"
            )->show();
            return;
        }

        editor->addToUndoList(
            UndoObject::createWithArray(created, UndoCommand::Paste),
            false
        );

        editor->m_editorUI->deselectAll();
        editor->m_editorUI->selectObjects(created, true);
        editor->m_editorUI->updateButtons();

        auto message = "Added " + std::to_string(created->count())
            + " decoration objects!";

        FLAlertLayer::create(
            "AutoDecoratorPro",
            message.c_str(),
            "Awesome!"
        )->show();
    }
};

$on_mod(Loaded) {
    log::info("AutoDecoratorPro decoration engine loaded!");
}
