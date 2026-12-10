#pragma once
#include <cmath>
#include <string_view>

inline constexpr char bicycle[] = "3853762162/test_bicycle_0kw_22";

inline bool exceedsRange(float metres)
{
    return std::isfinite(metres) && metres > 1200.0f;
}

inline bool outsideBicycleRange(std::string_view model, float metres, int target, int reserved)
{
    return model == bicycle && target >= 0 && reserved >= 0 && target != reserved &&
           exceedsRange(metres);
}
