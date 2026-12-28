#include "Decorator.hpp"
#include <Geode/binding/GameObject.hpp>
#include <fmt/format.h>

using namespace geode::prelude;

namespace decorator {

static std::string fmtNum(float value) {
    auto result = fmt::format("{:.3f}", value);
    while (!result.empty() && result.back() == '0')
        result.pop_back();
    if (!result.empty() && result.back() == '.')
        result.pop_back();
    if (result == "-0")
        result = "0";
    return result;
}

std::vector<SelectedObject> collectSelection(EditorUI* ui) {
    std::vector<SelectedObject> result;
    if (!ui)
        return result;

    auto selected = ui->getSelectedObjects();
    if (!selected)
        return result;

    for (auto object : CCArrayExt<GameObject*>(selected)) {
        auto pos = object->getPosition();
        auto rect = object->getObjectRect();

        result.push_back({
            object->m_objectID,
            pos.x,
            pos.y,
            object->getRotation(),
            object->m_scaleX,
            object->m_scaleY,
            object->m_objectType == GameObjectType::Solid,
            object->m_isFlipX,
            object->m_isFlipY,
            static_cast<int>(object->m_objectType),
            rect.size.width,
            rect.size.height,
            object->m_objectRadius,
            object->m_isDecoration || object->m_isDecoration2 ||
            object->m_isNoTouch || object->m_isPassable ||
            object->m_isTrigger
        });
    }

    return result;
}

std::string toObjectString(std::vector<DecoObject> const& objects) {
    std::string result;

    for (auto const& object : objects) {
        result += fmt::format(
            "1,{},2,{},3,{}",
            object.id,
            fmtNum(object.x),
            fmtNum(object.y)
        );

        if (object.flipX) result += ",4,1";
        if (object.flipY) result += ",5,1";
        if (object.rotation != 0)
            result += ",6," + fmtNum(object.rotation);
        if (object.mainColor > 0)
            result += fmt::format(",21,{}", object.mainColor);
        if (object.detailColor > 0)
            result += fmt::format(",22,{}", object.detailColor);
        if (object.zLayer != 0)
            result += fmt::format(",24,{}", object.zLayer);
        if (object.zOrder != 0)
            result += fmt::format(",25,{}", object.zOrder);
        if (object.scale != 1.f)
            result += ",32," + fmtNum(object.scale);

        if (object.scaleX * object.scale != 1.f ||
            object.scaleY * object.scale != 1.f) {
            result += ",128," + fmtNum(object.scaleX * object.scale);
            result += ",129," + fmtNum(object.scaleY * object.scale);
        }

        result += ";";
    }

    return result;
}

}
