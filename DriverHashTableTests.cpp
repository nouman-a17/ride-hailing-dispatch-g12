#include <iostream>
#include "DriverHashTable.h"
using namespace std;
int passed = 0;
int failed = 0;
void check(bool condition, const string &message)
{
    if (condition)
    {
        cout << "[PASS] " << message << endl;
        passed++;
    }
    else
    {
        cout << "[FAIL] " << message << endl;
        failed++;
    }
}
int main()
{
    DriverHashTable drivers;
    cout << "\n--- DRIVER INSERTION TESTS ---\n";
    check(drivers.isEmpty(), "Initially empty");
    check(drivers.driverCount() == 0, "Initial driver count");
    check(drivers.addDriver(101, "Ali", 0), "Add first driver");
    check(drivers.addDriver(102, "Ahmed", 1), "Add second driver");
    check(drivers.addDriver(103, "Usman", 2), "Add third driver");
    check(drivers.driverCount() == 3, "Correct driver count");
    check(!drivers.isEmpty(), "Hash table is not empty");
    cout << "\n--- VALIDATION TESTS ---\n";
    check(!drivers.addDriver(101, "Duplicate", 0), "Reject duplicate driver ID");
    check(!drivers.addDriver(-1, "Invalid", 0), "Reject negative driver ID");
    check(!drivers.addDriver(0, "Invalid", 0), "Reject zero driver ID");
    check(!drivers.addDriver(104, "", 0), "Reject empty name");
    check(!drivers.addDriver(104, "   ", 0), "Reject whitespace name");
    check(!drivers.addDriver(104, "Invalid", -1), "Reject negative location");
    check(drivers.driverCount() == 3, "Invalid insertions do not change count");
    cout << "\n--- SEARCH TESTS ---\n";
    Driver *driver = drivers.searchDriver(101);
    check(driver != nullptr, "Find existing driver");
    check(driver != nullptr && driver->name == "Ali", "Correct driver name");
    check(driver != nullptr && driver->location == 0, "Correct driver location");
    check(drivers.searchDriver(999) == nullptr, "Missing driver returns nullptr");
    check(drivers.searchDriver(-1) == nullptr, "Invalid search ID");
    cout << "\n--- COLLISION TESTS ---\n";
    check(drivers.addDriver(202, "Hamza", 1), "Insert first colliding driver");
    check(drivers.addDriver(303, "Bilal", 2), "Insert second colliding driver");
    check(drivers.searchDriver(101) != nullptr, "Original driver remains accessible");
    check(drivers.searchDriver(202) != nullptr, "Find first colliding driver");
    check(drivers.searchDriver(303) != nullptr, "Find second colliding driver");
    check(drivers.driverCount() == 5, "Correct count after collisions");
    cout << "\n--- DRIVER UPDATE TESTS ---\n";
    check(drivers.updateDriver(101, 3, 20), "Update driver successfully");
    driver = drivers.searchDriver(101);
    check(driver != nullptr && driver->location == 3, "Location updated correctly");
    check(driver != nullptr && driver->busyUntil == 20, "Availability updated correctly");
    check(!drivers.updateDriver(999, 1, 10), "Reject update for missing driver");
    check(!drivers.updateDriver(101, -1, 10), "Reject invalid location update");
    check(!drivers.updateDriver(101, 1, -10), "Reject negative availability time");
    cout << "\n--- TRIP HISTORY TESTS ---\n";
    Trip trip1 = {101, 1, 250.0, 3};
    Trip trip2 = {101, 2, 350.0, 7};
    Trip trip3 = {102, 3, 200.0, 4};
    check(drivers.addTrip(101, trip1), "Add first trip");
    check(drivers.addTrip(101, trip2), "Add second trip");
    check(drivers.addTrip(102, trip3), "Add trip to another driver");
    driver = drivers.searchDriver(101);
    Driver *secondDriver = drivers.searchDriver(102);
    check(driver != nullptr && driver->history.tripCount() == 2, "Correct first driver trip count");
    check(driver != nullptr && driver->history.totalFare() == 600.0, "Correct total fare");
    check(driver != nullptr && driver->history.averageWait() == 5.0,
          "Correct average waiting time");
    check(secondDriver != nullptr && secondDriver->history.tripCount() == 1,
          "Separate trip history for second driver");
    check(!drivers.addTrip(102, trip1), "Reject mismatched driver ID");
    check(!drivers.addTrip(999, trip1), "Reject trip for missing driver");
    cout << "\n--- INDEXED ACCESS TESTS ---\n";
    bool validAccess = true;
    for (int i = 0; i < drivers.driverCount(); i++)
    {
        if (drivers.driverAt(i) == nullptr)
        {
            validAccess = false;
        }
    }
    check(validAccess, "Access all drivers by index");
    check(drivers.driverAt(-1) == nullptr, "Reject negative index");
    check(drivers.driverAt(5) == nullptr, "Reject out-of-range index");
    cout << "\n--- DISPLAY DRIVERS ---\n";
    drivers.displayDrivers();
    cout << "\n--- CLEAR AND REINSERTION TESTS ---\n";
    drivers.clear();
    check(drivers.isEmpty(), "Hash table empty after clearing");
    check(drivers.driverCount() == 0, "Count reset after clearing");
    check(drivers.searchDriver(101) == nullptr, "Old driver removed");
    check(drivers.addDriver(501, "Hassan", 0), "Reinsert driver after clearing");
    check(drivers.driverCount() == 1, "Correct count after reinsertion");
    cout << "\n--- TEST SUMMARY ---\n";
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;
    cout << "Total: " << passed + failed << endl;
    return failed == 0 ? 0 : 1;
}