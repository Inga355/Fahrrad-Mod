#pragma once
#include "BicycleRange.h"

// A positive lot ID is meaningful only in the current disposable save.
inline bool rejectRack(std::string_view model, int target, int rack, bool returning)
{
    return rack > 0 && target == rack && !returning && !model.empty() && model != bicycle;
}
