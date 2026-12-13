#include "TripList.h"
#include <iostream>
using namespace std;
int passed = 0;
int failed = 0;
void check(bool condition, const char *message)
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
    TripList trips;
    cout << "--- TRIP LIST TESTS ---" << endl;
    cout << endl;
    check(trips.isEmpty(), "Initially empty");
    check(trips.tripCount() == 0, "Initial trip count");
    check(trips.totalFare() == 0, "Initial total fare");
    check(trips.averageWait() == 0, "Initial average wait");
    check(trips.addTrip({101, 1, 250.0, 3}), "Add first trip");
    check(trips.addTrip({101, 2, 300.0, 5}), "Add second trip");
    check(trips.addTrip({101, 3, 350.0, 7}), "Add third trip");
    check(!trips.isEmpty(), "List is not empty");
    check(trips.tripCount() == 3, "Correct trip count");
    check(trips.totalFare() == 900.0, "Correct total fare");
    check(trips.averageWait() == 5.0, "Correct average wait");
    check(!trips.addTrip({-1, 4, 200.0, 2}), "Reject invalid driver ID");
    check(!trips.addTrip({101, 0, 200.0, 2}), "Reject invalid request ID");
    check(!trips.addTrip({101, 4, -200.0, 2}), "Reject negative fare");
    check(!trips.addTrip({101, 4, 200.0, -2}), "Reject negative waiting time");
    check(trips.tripCount() == 3, "Invalid trips do not change count");
    cout << "\n--- TRIP HISTORY ---\n" << endl;
    trips.displayTrips();
    trips.clear();
    check(trips.isEmpty(), "List empty after clearing");
    check(trips.tripCount() == 0, "Count reset after clearing");
    check(trips.totalFare() == 0, "Fare reset after clearing");
    check(trips.averageWait() == 0, "Average reset after clearing");
    check(trips.addTrip({101, 4, 400.0, 8}), "Add trip after clearing");
    check(trips.tripCount() == 1, "Correct count after reinsertion");
    cout << "\n--- TEST SUMMARY ---" << endl;
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;
    cout << "Total: " << passed + failed << endl;
    return failed == 0 ? 0 : 1;
}