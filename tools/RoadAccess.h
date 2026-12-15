#pragma once
#include "BicycleRange.h"

// Check model access only after applying road direction and closures.
inline bool allowsRoad(std::string_view model, bool cycleOnly)
{
    return !cycleOnly || isBicycle(model);
}
