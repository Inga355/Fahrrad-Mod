#include "ParkingAccess.h"
#include <cassert>
#include <limits>

int main()
{
    assert(rejectRack("personal_f126", 41, 41, false));
    assert(rejectRack("3853762162/test_bicycle_0kw", 41, 41, false));
    assert(!rejectRack(bicycle, 41, 41, false));
    assert(!rejectRack("personal_f126", 41, 41, true));
    assert(!rejectRack("personal_f126", 42, 41, false));
    assert(!rejectRack("", 41, 41, false));
    assert(!rejectRack("personal_f126", 0, 0, false));
    // The same measured connection is restricted outbound and allowed home.
    assert(outsideBicycleRange(bicycle, 1680.59f, 33, 38));
    assert(!outsideBicycleRange(bicycle, 1680.59f, 38, 38));
    assert(outsideBicycleRange(bicycle, 1668.93f, 25, 28));
    assert(outsideBicycleRange(bicycle, std::nextafter(1200.f, 1201.f), 25, 28));
    assert(!outsideBicycleRange(bicycle, 1200.f, 25, 28));
    assert(!outsideBicycleRange(bicycle, 1042.68f, 33, 28));
    assert(!outsideBicycleRange(bicycle, 1668.93f, 28, 28));
    assert(!outsideBicycleRange(bicycle, 1668.93f, 25, -1));
    assert(!outsideBicycleRange(bicycle, 1668.93f, -1, 28));
    assert(!outsideBicycleRange(bicycle, std::numeric_limits<float>::infinity(), 25, 28));
    assert(!outsideBicycleRange(bicycle, std::numeric_limits<float>::quiet_NaN(), 25, 28));
    assert(!outsideBicycleRange("personal_f126", 1668.93f, 25, 28));
    assert(!outsideBicycleRange("3853762162/test_bicycle_0kw", 1668.93f, 25, 28));
}
