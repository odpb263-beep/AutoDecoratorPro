#pragma once
#include <Geode/ui/Popup.hpp>

#include <Geode/Geode.hpp>

class StyleMenu : public geode::Popup<> {
protected:
    int m_style = 0;
    cocos2d::CCLabelBMFont* m_title = nullptr;
    cocos2d::CCLabelBMFont* m_preview = nullptr;

    bool setup() override;
    void previous(cocos2d::CCObject*);
    void next(cocos2d::CCObject*);
    void apply(cocos2d::CCObject*);

    void updatePreview();

public:
    static StyleMenu* create();
};
