#ifndef DRIVER_HASH_TABLE_H
#define DRIVER_HASH_TABLE_H
#include <string>
#include "TripList.h"
struct Driver
{
    int id;
    std::string name;
    int location;
    int busyUntil;
    TripList history;
};
class DriverHashTable
{
  private:
    static const int TABLE_SIZE = 101;
    struct DriverNode
    {
        Driver data;
        DriverNode *next;
    };
    DriverNode *table[TABLE_SIZE];
    int count;
    int hashFunction(int id) const;

  public:
    DriverHashTable();
    ~DriverHashTable();
    DriverHashTable(const DriverHashTable &) = delete;
    DriverHashTable &operator=(const DriverHashTable &) = delete;
    bool addDriver(int id, const std::string &name, int location);
    Driver *searchDriver(int id);
    const Driver *searchDriver(int id) const;
    bool updateDriver(int id, int location, int busyUntil);
    bool addTrip(int driverId, const Trip &trip);
    Driver *driverAt(int index);
    const Driver *driverAt(int index) const;
    void displayDrivers() const;
    int driverCount() const;
    bool isEmpty() const;
    void clear();
    bool save(std::ostream &out) const;
    bool load(std::istream &in);
};
#endif