#include <iostream>
#include "DriverAdapter.h"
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
    DriverHashTable table;
    DriverAdapter adapter(table);
    check(adapter.driverCount() == 0, "Empty driver table");
    table.addDriver(1, "Ali Ahmed", 2);
    table.addDriver(2, "Usman Khan", 4);
    table.addDriver(3, "Hassan Ali", 6);
    check(adapter.driverCount() == 3, "Correct driver count");
    DispatchDriver driver = adapter.driverAt(0);
    check(driver.id == 1, "Correct driver ID");
    check(driver.location == 2, "Correct driver location");
    check(driver.busyUntil == 0, "Correct driver availability");
    check(adapter.driverAt(-1).id == -1, "Reject negative index");
    check(adapter.driverAt(3).id == -1, "Reject out of range index");
    DispatchTrip trip = {1, 101, 350.0, 5};
    check(adapter.assignTrip(trip, 7, 20), "Assign valid trip");
    Driver *updated = table.searchDriver(1);
    check(updated->location == 7, "Update driver location");
    check(updated->busyUntil == 20, "Update driver availability");
    check(updated->history.tripCount() == 1, "Record trip in linked list");
    check(updated->history.totalFare() == 350.0, "Record correct fare");
    check(updated->history.averageWait() == 5.0, "Record correct waiting time");
    check(!adapter.assignTrip({99, 102, 200, 3}, 4, 10), "Reject unknown driver");
    check(!adapter.assignTrip({1, 102, 200, 3}, -1, 10), "Reject invalid destination");
    check(!adapter.assignTrip({1, 102, 200, 3}, 4, -1), "Reject invalid availability");
    check(!adapter.assignTrip({1, 102, -200, 3}, 4, 30), "Reject negative fare");
    check(!adapter.assignTrip({1, 102, 200, -3}, 4, 30), "Reject negative waiting time");
    check(updated->location == 7, "Preserve location after invalid assignment");
    check(updated->busyUntil == 20, "Preserve availability after invalid assignment");
    check(updated->history.tripCount() == 1, "Preserve history after invalid assignment");
    cout << "\n============================" << endl;
    cout << "Driver Adapter Test Results" << endl;
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;
    cout << "Total: " << passed + failed << endl;
    cout << "============================" << endl;
    return failed == 0 ? 0 : 1;
}