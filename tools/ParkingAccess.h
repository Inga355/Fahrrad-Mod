#pragma once
#include "BicycleRange.h"

inline bool registeredRack(std::string_view definition)
{
    return definition == "1900120120/soviet_bicycle_rack";
}

// Dealer allocation passes no trip distance. Unknown distances preserve stock range.
inline bool rejectParking(std::string_view model, bool rack, bool returning, float metres = -1)
{
    if (returning || model.empty()) return false;
    return model == bicycle ? exceedsRange(metres) : rack;
}
