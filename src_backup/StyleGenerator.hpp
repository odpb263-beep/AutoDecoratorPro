#pragma once

#include "Decorator.hpp"
#include <vector>

namespace stylegen {
    std::vector<DecoObject> generate(
        std::vector<SelectedObject> const& selection,
        int style,
        float intensity
    );
}
