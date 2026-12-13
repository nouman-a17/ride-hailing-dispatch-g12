#include <iostream>
#include <cmath>
#include "WeightedGraph.h"
#include "DriverAdapter.h"
#include "DispatchSystem.h"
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
    // Nouman's Road Engine
    WeightedGraph graph;
    graph.addLocation("A");
    graph.addLocation("B");
    graph.addLocation("C");
    graph.addLocation("Disconnected");
    graph.addRoad(0, 1, 3);
    graph.addRoad(1, 2, 1);
    // Driver Management
    DriverHashTable drivers;
    drivers.addDriver(30, "Ali Ahmed", 2);
    drivers.addDriver(20, "Usman Khan", 1);
    drivers.addDriver(10, "Hassan Ali", 1);
    DriverAdapter adapter(drivers);
    // Sawaira's Dispatch System
    DispatchSystem dispatch(graph, adapter);
    check(adapter.driverCount() == 3, "Connect driver hash table");
    check(!dispatch.requestRide("Invalid Rider", 0, 3), "Reject unreachable destination");
    check(dispatch.requestRide("First Rider", 0, 2), "Accept first ride request");
    check(dispatch.requestRide("Second Rider", 0, 1), "Accept second ride request");
    check(dispatch.pendingCount() == 2, "Store requests in queue");
    check(dispatch.surgeMultiplier(0) == 1.5, "Calculate surge pricing");
    check(dispatch.dispatchPending() == 2, "Dispatch both ride requests");
    check(dispatch.pendingCount() == 0, "Remove assigned requests from queue");
    Driver *first = drivers.searchDriver(10);
    Driver *second = drivers.searchDriver(20);
    check(first != nullptr && first->location == 2, "Update first driver location");
    check(first != nullptr && first->busyUntil == 7, "Update first driver availability");
    check(second != nullptr && second->location == 1, "Update second driver location");
    check(first != nullptr && first->history.tripCount() == 1, "Record first driver trip");
    check(second != nullptr && second->history.tripCount() == 1, "Record second driver trip");
    check(dispatch.totalWaitMinutes() == 6, "Calculate total waiting time");
    check(dispatch.totalFareAmount() == 470.0, "Calculate total fare");
    // Complete 200-request simulation
    int assignedBefore = dispatch.assignedCount();
    int simulated = dispatch.simulate(200);
    check(simulated > 0, "Run ride simulation");
    check(simulated + dispatch.pendingCount() == 200, "Generate 200 ride requests");
    check(dispatch.advanceTime(10000), "Advance simulation clock");
    check(dispatch.assignedCount() - assignedBefore == 200, "Assign all 200 simulated rides");
    check(dispatch.pendingCount() == 0, "Clear all pending requests");
    int totalTrips = 0;
    double totalFare = 0;
    for (int i = 0; i < drivers.driverCount(); i++)
    {
        const Driver *driver = drivers.driverAt(i);
        totalTrips += driver->history.tripCount();
        totalFare += driver->history.totalFare();
    }
    check(totalTrips == 202, "Record all 202 trips in linked lists");
    check(fabs(totalFare - dispatch.totalFareAmount()) < 0.000001,
          "Match driver earnings with dispatch revenue");
    cout << "\n============================" << endl;
    cout << "Integration Test Results" << endl;
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;
    cout << "Total: " << passed + failed << endl;
    cout << "============================" << endl;
    cout << "\nSimulation Statistics" << endl;
    cout << "Total assigned rides: " << dispatch.assignedCount() << endl;
    cout << "Total revenue: " << dispatch.totalFareAmount() << endl;
    cout << "Average waiting time: "
         << static_cast<double>(dispatch.totalWaitMinutes()) / dispatch.assignedCount()
         << " minutes" << endl;
    return failed == 0 ? 0 : 1;
}