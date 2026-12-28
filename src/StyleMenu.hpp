#pragma once
#include <Geode/Geode.hpp>

class StyleMenu : public cocos2d::CCLayer {
    int m_style = 0;
    cocos2d::CCLabelBMFont* m_title = nullptr;
    cocos2d::CCLabelBMFont* m_preview = nullptr;

    void previous(cocos2d::CCObject*);
    void next(cocos2d::CCObject*);
    void apply(cocos2d::CCObject*);
    void close(cocos2d::CCObject*);
    void updatePreview();

public:
    static StyleMenu* create();
    bool init() override;
};
