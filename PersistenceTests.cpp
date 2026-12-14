#include <iostream>
#include <fstream>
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
    DriverHashTable original;

    original.addDriver(1, "Ali Ahmed", 5);
    original.addDriver(102, "Usman Khan", 8);
    original.addDriver(3, "Hassan Ali", 2);

    original.updateDriver(1, 5, 20);

    original.addTrip(1, {1, 101, 250.50, 5});
    original.addTrip(1, {1, 102, 350.50, 7});
    original.addTrip(102, {102, 103, 500.00, 4});

    // Save driver data
    ofstream out("drivers_test.txt");

    check(out.is_open(), "Open file for saving");
    check(original.save(out), "Save driver data");

    out.close();

    check(!out.fail(), "Close saved file successfully");

    // Load driver data
    DriverHashTable loaded;

    ifstream in("drivers_test.txt");

    check(in.is_open(), "Open saved file");
    check(loaded.load(in), "Load driver data");

    in.close();

    check(loaded.driverCount() == 3,
          "Restore total driver count");

    Driver *driver = loaded.searchDriver(1);

    check(driver != nullptr, "Restore driver ID");

    if (driver != nullptr)
    {
        check(driver->name == "Ali Ahmed",
              "Restore driver name with spaces");

        check(driver->location == 5,
              "Restore driver location");

        check(driver->busyUntil == 20,
              "Restore driver availability");

        check(driver->history.tripCount() == 2,
              "Restore trip history");

        check(driver->history.totalFare() == 601.0,
              "Restore total fare");

        check(driver->history.averageWait() == 6.0,
              "Restore average waiting time");
    }

    check(loaded.searchDriver(102) != nullptr,
          "Restore driver with hash collision");

    Driver *third = loaded.searchDriver(3);

    check(third != nullptr && third->history.isEmpty(),
          "Restore empty trip history");

    // Test corrupted data
    ofstream bad("invalid_drivers_test.txt");

    bad << "1\n";
    bad << "9 2 0\n";
    bad << "Test Driver\n";
    bad << "1\n";
    bad << "99 101 200 5\n";

    bad.close();

    ifstream badInput("invalid_drivers_test.txt");

    check(!loaded.load(badInput),
          "Reject invalid trip driver ID");

    badInput.close();

    check(loaded.driverCount() == 3,
          "Preserve existing data after failed load");

    check(loaded.searchDriver(1) != nullptr,
          "Preserve existing driver after failed load");

    cout << "\n============================" << endl;
    cout << "Persistence Test Results" << endl;
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;
    cout << "Total: " << passed + failed << endl;
    cout << "============================" << endl;

    return failed == 0 ? 0 : 1;
}