#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(AutoDecoratorEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto style = Mod::get()->getSettingValue<int64_t>("style");
        auto intensity = Mod::get()->getSettingValue<double>("intensity");

        log::info("AutoDecoratorPro loaded!");
        log::info("Selected style: {}", style);
        log::info("Decoration intensity: {}", intensity);

        return true;
    }
};

$on_mod(Loaded) {
    log::info("AutoDecoratorPro v0.2.0 loaded!");
}
