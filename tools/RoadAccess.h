#pragma once
#include "BicycleRange.h"

// For a known, marked two-way road. Direction and closures still apply to bicycles.
inline bool allowsRoad(std::string_view model, bool cycleOnly)
{
    return !cycleOnly || isBicycle(model);
}
