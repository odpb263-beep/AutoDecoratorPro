#include "StyleGenerator.hpp"
#include <algorithm>
#include <cmath>

namespace stylegen {

struct Style {
    int color;
    int detail;
    int layer;
    float scale;
    float spread;
};

static Style getStyle(int index) {
    static Style styles[31] = {
        {1,2,1,0.8f,12}, {2,3,1,1.0f,16},
        {3,4,2,0.7f,20}, {4,5,2,1.2f,24},
        {5,6,1,0.9f,14}, {6,7,2,1.1f,18},
        {7,8,1,0.75f,22}, {8,9,2,1.3f,26},
        {9,10,1,0.85f,15}, {10,11,2,1.0f,19},
        {11,12,1,0.95f,23}, {12,13,2,1.15f,27},
        {13,14,1,0.8f,13}, {14,15,2,1.2f,17},
        {15,16,1,0.9f,21}, {16,17,2,1.1f,25},
        {17,18,1,0.7f,14}, {18,19,2,1.25f,18},
        {19,20,1,0.85f,22}, {20,21,2,1.0f,26},
        {21,22,1,0.95f,16}, {22,23,2,1.15f,20},
        {23,24,1,0.75f,24}, {24,25,2,1.3f,28},
        {25,26,1,0.9f,15}, {26,27,2,1.1f,19},
        {27,28,1,0.8f,23}, {28,29,2,1.2f,27},
        {29,30,1,0.95f,17}, {30,31,2,1.05f,21},
        {31,32,1,1.25f,25}
    };

    return styles[std::clamp(index, 0, 30)];
}

std::vector<DecoObject> generate(
    std::vector<SelectedObject> const& selection,
    int styleIndex,
    float intensity
) {
    std::vector<DecoObject> result;

    auto style = getStyle(styleIndex);
    intensity = std::clamp(intensity, 0.2f, 2.0f);

    int count = std::clamp(
        static_cast<int>(std::round(intensity * 2.f)),
        1, 4
    );

    for (auto const& object : selection) {
        if (object.isDeco || object.id <= 0)
            continue;

        float spread = style.spread * intensity;
        float baseScale = style.scale * intensity;

        for (int i = 0; i < count; ++i) {
            float angle = (360.f / count) * i;
            float radians = angle * 3.14159265f / 180.f;

            DecoObject deco;
            deco.id = 211;
            deco.x = object.x + std::cos(radians) *
                (object.width * 0.5f + spread);
            deco.y = object.y + std::sin(radians) *
                (object.height * 0.5f + spread);
            deco.rotation = angle;
            deco.scale = baseScale;
            deco.mainColor = style.color;
            deco.detailColor = style.detail;
            deco.zLayer = style.layer;
            deco.zOrder = 1;

            result.push_back(deco);
        }
    }

    return result;
}

}
