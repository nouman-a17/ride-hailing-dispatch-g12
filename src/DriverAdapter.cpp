#include "DriverAdapter.h"
DriverAdapter::DriverAdapter(DriverHashTable &driverTable) : drivers(driverTable)
{
}
int DriverAdapter::driverCount() const
{
    return drivers.driverCount();
}
DispatchDriver DriverAdapter::driverAt(int index) const
{
    const Driver *driver = drivers.driverAt(index);
    if (driver == nullptr)
    {
        return {-1, -1, -1};
    }
    return {driver->id, driver->location, driver->busyUntil};
}
bool DriverAdapter::assignTrip(const DispatchTrip &trip, int drop, int busyUntil)
{
    Driver *driver = drivers.searchDriver(trip.driverId);
    if (driver == nullptr || drop < 0 || busyUntil < 0)
    {
        return false;
    }
    Trip newTrip = {trip.driverId, trip.requestId, trip.fare, trip.wait};
    if (!drivers.addTrip(trip.driverId, newTrip))
    {
        return false;
    }
    driver->location = drop;
    driver->busyUntil = busyUntil;
    return true;
}