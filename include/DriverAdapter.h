#ifndef DRIVER_ADAPTER_H
#define DRIVER_ADAPTER_H
#include "DriverHashTable.h"
#include "DispatchSystem.h"
class DriverAdapter : public DispatchDriverData
{
  private:
    DriverHashTable &drivers;

  public:
    explicit DriverAdapter(DriverHashTable &driverTable);
    int driverCount() const override;
    DispatchDriver driverAt(int index) const override;
    bool assignTrip(const DispatchTrip &trip, int drop, int busyUntil) override;
};
#endif