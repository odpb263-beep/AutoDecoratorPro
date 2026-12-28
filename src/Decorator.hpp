#pragma once

#include <Geode/Geode.hpp>
#include <Geode/binding/EditorUI.hpp>
#include <vector>
#include <string>

struct SelectedObject {
    int id = 0;
    float x = 0.f, y = 0.f;
    float rotation = 0.f;
    float scaleX = 1.f, scaleY = 1.f;
    bool solid = false;
    bool flipX = false, flipY = false;
    int type = 0;
    float width = 0.f, height = 0.f;
    float radius = 0.f;
    bool isDeco = false;
};

struct DecoObject {
    int id = 0;
    float x = 0.f, y = 0.f;
    float rotation = 0.f;
    float scale = 1.f;
    float scaleX = 1.f, scaleY = 1.f;
    int mainColor = 0, detailColor = 0;
    int zLayer = 0, zOrder = 0;
    bool flipX = false, flipY = false;
};

namespace decorator {
    std::vector<SelectedObject> collectSelection(EditorUI* ui);
    std::string toObjectString(std::vector<DecoObject> const& objects);
}
