\
    #include <Geode/Geode.hpp>
    #include <Geode/modify/EditorUI.hpp>

    using namespace geode::prelude;

    // Prototype integration point. The editor button is deliberately non-destructive:
    // it does not alter level objects until selection enumeration and undo-safe
    // object insertion are implemented against the exact target GD/Geode bindings.
    class $modify(AutoDecoratorEditorUI, EditorUI) {
        bool init(LevelEditorLayer* editorLayer) {
            if (!EditorUI::init(editorLayer))
                return false;

            log::info("AutoDecoratorPro loaded in the level editor.");
            return true;
        }
    };

    $on_mod(Loaded) {
        log::info("AutoDecoratorPro v0.1.0 loaded. 32 decoration presets are available in mod settings.");
    }
