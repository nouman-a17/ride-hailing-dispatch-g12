#include "DispatchSystem.h"
#include "WeightedGraph.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
int passed = 0;
int failed = 0;
void check(bool condition)
{
    if (condition)
    {
        ++passed;
        std::cout << "[PASS] Test " << passed + failed << '\n';
    }
    else
    {
        ++failed;
        std::cout << "[FAIL] Test " << passed + failed << '\n';
        std::exit(1);
    }
}
class TestDrivers : public DispatchDriverData
{
  public:
    DispatchDriver entries[3]{{30, 2, 0}, {20, 1, 0}, {10, 1, 0}};
    int count = 3;
    int recorded = 0;
    bool acceptsTrips = true;
    DispatchTrip lastTrip{};
    int driverCount() const override
    {
        return count;
    }
    DispatchDriver driverAt(int index) const override
    {
        return entries[index];
    }
    bool assignTrip(const DispatchTrip &trip, int drop, int busyUntil) override
    {
        if (!acceptsTrips)
        {
            return false;
        }
        for (int i = 0; i < count; ++i)
        {
            if (entries[i].id == trip.driverId)
            {
                entries[i].location = drop;
                entries[i].busyUntil = busyUntil;
                lastTrip = trip;
                ++recorded;
                return true;
            }
        }
        return false;
    }
};
void testQueue()
{
    RideQueue queue;
    RideRequest next{};
    check(!queue.peek(next) && !queue.dequeue(next));
    queue.enqueue({1, "Rider \"A\"", 1, 0, 0});
    queue.enqueue({2, "Rider B", 1, 2, 3});
    check(queue.countInZone(1) == 2 && queue.size() == 2);
    check(queue.peek(next) && next.id == 1 && queue.size() == 2);
    std::ofstream out("test_queue.txt");
    check(queue.save(out));
    out.close();
    RideQueue restored;
    std::ifstream in("test_queue.txt");
    check(restored.load(in));
    in.close();
    std::ofstream invalidOut("test_invalid_queue.txt");
    invalidOut << "1 0 2 0 \"Incomplete name\n";
    invalidOut.close();
    std::ifstream invalid("test_invalid_queue.txt");
    check(!restored.load(invalid));
    invalid.close();
    check(restored.dequeue(next) && next.id == 1 && next.rider == "Rider \"A\"");
    check(restored.dequeue(next) && next.id == 2 && next.requestedAt == 3);
    check(!restored.dequeue(next));
    restored.enqueue({3, "Rider C", 0, 1, 4});
    check(restored.dequeue(next) && next.id == 3);
}
void testQueueValidation()
{
    RideQueue queue;
    RideRequest next{};
    queue.enqueue({1, "Original rider", 0, 1, 0});
    const std::string invalidRecords[] = {"0 0 1 0 \"Invalid ID\"\n",
                                          "2 -1 1 0 \"Invalid pickup\"\n",
                                          "2 0 -1 0 \"Invalid drop\"\n",
                                          "2 0 1 -5 \"Invalid time\"\n",
                                          "2 0 1 0 \"\"\n",
                                          "2 0 1 0 \"Unclosed name\n",
                                          "2 0 1 0 \"Rider\" extra\n",
                                          "2 0\n1 0 \"Split record\"\n"};
    for (int i = 0; i < 8; i++)
    {
        std::ofstream out("test_validation.txt");
        out << invalidRecords[i];
        out.close();
        std::ifstream in("test_validation.txt");
        check(in.is_open());
        check(!queue.load(in));
        in.close();
        check(queue.size() == 1);
        check(queue.peek(next) && next.id == 1 && next.rider == "Original rider");
    }
}
void testDispatch(const WeightedGraph &graph)
{
    TestDrivers drivers;
    DispatchSystem dispatch(graph, drivers);
    check(!dispatch.requestRide("Unreachable rider", 0, 3));
    check(!dispatch.requestRide(" ", 0, 2));
    check(dispatch.requestRide("First rider", 0, 2));
    check(dispatch.requestRide("Second rider", 0, 1));
    check(dispatch.surgeMultiplier(0) == 1.5);
    drivers.acceptsTrips = false;
    check(dispatch.dispatchPending() == 0 && dispatch.pendingCount() == 2);
    drivers.acceptsTrips = true;
    check(dispatch.dispatchPending() == 2 && dispatch.pendingCount() == 0);
    check(drivers.recorded == 2 && drivers.lastTrip.requestId == 2);
    check(drivers.entries[2].location == 2 && drivers.entries[2].busyUntil == 7);
    check(drivers.entries[1].location == 1 && drivers.entries[1].busyUntil == 6);
    check(dispatch.totalWaitMinutes() == 6 && dispatch.totalFareAmount() == 470.0);
}
void testClockAndPersistence(const WeightedGraph &graph)
{
    TestDrivers drivers;
    drivers.count = 1;
    drivers.entries[0] = {30, 0, 5};
    DispatchSystem dispatch(graph, drivers);
    check(dispatch.requestRide("Waiting rider", 0, 1));
    check(!dispatch.advanceTime(-1));
    check(dispatch.advanceTime(4) && dispatch.pendingCount() == 1);
    std::ofstream stateOut("test_state.txt");
    std::ofstream pendingOut("test_pending.txt");
    check(dispatch.save(stateOut, pendingOut));
    stateOut.close();
    pendingOut.close();
    DispatchSystem restored(graph, drivers);
    std::ifstream stateIn("test_state.txt");
    std::ifstream pendingIn("test_pending.txt");
    check(restored.load(stateIn, pendingIn));
    stateIn.close();
    pendingIn.close();
    check(restored.currentTime() == 4 && restored.pendingCount() == 1);
    std::ofstream wrongStateOut("test_wrong_state.txt");
    wrongStateOut << "4 3 0 0 0";
    wrongStateOut.close();
    std::ofstream wrongPendingOut("test_wrong_pending.txt");
    wrongPendingOut << "1 0 1 0 \"Waiting rider\"";
    wrongPendingOut.close();
    std::ifstream wrongState("test_wrong_state.txt");
    std::ifstream wrongPending("test_wrong_pending.txt");
    check(!restored.load(wrongState, wrongPending));
    wrongState.close();
    wrongPending.close();
    check(restored.advanceTime(8));
    check(restored.currentTime() == 12 && restored.pendingCount() == 0);
    check(drivers.lastTrip.wait == 5 && drivers.entries[0].busyUntil == 8);
}
void testSimulation(const WeightedGraph &graph)
{
    TestDrivers drivers;
    DispatchSystem dispatch(graph, drivers);
    const int duringSimulation = dispatch.simulate();
    check(duringSimulation > 0 && duringSimulation + dispatch.pendingCount() == 200);
    check(dispatch.advanceTime(10000));
    check(dispatch.assignedCount() == 200 && drivers.recorded == 200 &&
          dispatch.pendingCount() == 0);
    std::cout << "200 simulated rides assigned. Total wait: " << dispatch.totalWaitMinutes()
              << " minutes. Total fare: " << dispatch.totalFareAmount() << '\n';
}
int main()
{
    WeightedGraph graph;
    graph.addLocation("A");
    graph.addLocation("B");
    graph.addLocation("C");
    graph.addLocation("Disconnected");
    graph.addRoad(0, 1, 3);
    graph.addRoad(1, 2, 1);
    testQueue();
    testQueueValidation();
    testDispatch(graph);
    testClockAndPersistence(graph);
    testSimulation(graph);
    std::cout << "\n================================\n";
    std::cout << "SIMULATION TEST SUMMARY\n";
    std::cout << "================================\n";
    std::cout << "Total tests: " << passed + failed << '\n';
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';
    std::cout << "================================\n";
    return 0;
}
