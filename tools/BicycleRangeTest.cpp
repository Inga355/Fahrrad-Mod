#include "ParkingAccess.h"
#include <cassert>
#include <limits>

int main()
{
    constexpr auto dealer = "1900120121/soviet_bicycle_dealer";
    assert(rejectDealerSale(dealer, "personal_f126"));
    assert(rejectDealerSale(dealer, "3853762162/test_bicycle_0kw"));
    assert(!rejectDealerSale(dealer, bicycle));
    assert(!rejectDealerSale(dealer, speedBicycle));
    assert(!isBicycle("1900120123/test_bicycle_0kw_30x"));
    assert(!isBicycle("3853762162/test_bicycle_0kw_30"));
    assert(!rejectParking(speedBicycle, true, false, 1200));
    assert(rejectParking(speedBicycle, false, false, 1201));
    assert(!rejectParking(speedBicycle, true, true, 1800));
    assert(outsideBicycleRange(speedBicycle, 1300, 1, 2));
    assert(!rejectDealerSale(dealer, ""));
    assert(!rejectDealerSale("cardealer", "personal_f126"));
    assert(!rejectDealerSale("cardealer", bicycle));
    assert(!rejectDealerSale("1900120121/soviet_bicycle_dealer2", "personal_f126"));
    assert(!rejectDealerSale("", "personal_f126"));
    assert(registeredRack("1900120120/soviet_bicycle_rack"));
    assert(!registeredRack("parking_small"));
    assert(!registeredRack("1900120120/soviet_bicycle_rack_extra"));
    assert(!registeredRack("1900120121/soviet_bicycle_rack"));
    assert(!registeredRack(""));
    assert(rejectParking("personal_f126", true, false));
    assert(rejectParking("3853762162/test_bicycle_0kw", true, false));
    assert(!rejectParking(bicycle, true, false));
    assert(!rejectParking("personal_f126", true, true));
    assert(!rejectParking("personal_f126", false, false, 1800));
    assert(!rejectParking("", true, false));
    for (bool rack : {false, true})
    {
        assert(!rejectParking(bicycle, rack, false, 1200));
        assert(rejectParking(bicycle, rack, false, std::nextafter(1200.f, 1201.f)));
        assert(!rejectParking(bicycle, rack, true, 1800));
        assert(!rejectParking(bicycle, rack, false, -1));
    }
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
