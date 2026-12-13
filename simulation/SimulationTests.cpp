#include "DispatchSystem.h"
#include "WeightedGraph.h"

#include <cassert>
#include <iostream>
#include <sstream>

class TestDrivers : public DispatchDriverData {
public:
    DispatchDriver entries[3]{{30, 2, 0}, {20, 1, 0}, {10, 1, 0}};
    int count = 3;
    int recorded = 0;
    bool acceptsTrips = true;
    DispatchTrip lastTrip{};

    int driverCount() const override { return count; }
    DispatchDriver driverAt(int index) const override { return entries[index]; }

    bool assignTrip(const DispatchTrip& trip, int drop, int busyUntil) override {
        if (!acceptsTrips) {
            return false;
        }
        for (int i = 0; i < count; ++i) {
            if (entries[i].id == trip.driverId) {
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

void testQueue() {
    RideQueue queue;
    RideRequest next{};
    assert(!queue.peek(next) && !queue.dequeue(next));
    queue.enqueue({1, "Rider \"A\"", 1, 0, 0});
    queue.enqueue({2, "Rider B", 1, 2, 3});
    assert(queue.countInZone(1) == 2 && queue.size() == 2);
    assert(queue.peek(next) && next.id == 1 && queue.size() == 2);

    std::stringstream file;
    assert(queue.save(file));
    RideQueue restored;
    assert(restored.load(file));
    std::istringstream invalid("1 0 2 0 \"Incomplete name\n");
    assert(!restored.load(invalid));
    assert(restored.dequeue(next) && next.id == 1 && next.rider == "Rider \"A\"");
    assert(restored.dequeue(next) && next.id == 2 && next.requestedAt == 3);
    assert(!restored.dequeue(next));
    restored.enqueue({3, "Rider C", 0, 1, 4});
    assert(restored.dequeue(next) && next.id == 3);
}

void testDispatch(const WeightedGraph& graph) {
    TestDrivers drivers;
    DispatchSystem dispatch(graph, drivers);
    assert(!dispatch.requestRide("Unreachable rider", 0, 3));
    assert(!dispatch.requestRide(" ", 0, 2));
    assert(dispatch.requestRide("First rider", 0, 2));
    assert(dispatch.requestRide("Second rider", 0, 1));
    assert(dispatch.surgeMultiplier(0) == 1.5);

    drivers.acceptsTrips = false;
    assert(dispatch.dispatchPending() == 0 && dispatch.pendingCount() == 2);
    drivers.acceptsTrips = true;
    assert(dispatch.dispatchPending() == 2 && dispatch.pendingCount() == 0);
    assert(drivers.recorded == 2 && drivers.lastTrip.requestId == 2);
    assert(drivers.entries[2].location == 2 && drivers.entries[2].busyUntil == 7);
    assert(drivers.entries[1].location == 1 && drivers.entries[1].busyUntil == 6);
    assert(dispatch.totalWaitMinutes() == 6 && dispatch.totalFareAmount() == 470.0);
}

void testClockAndPersistence(const WeightedGraph& graph) {
    TestDrivers drivers;
    drivers.count = 1;
    drivers.entries[0] = {30, 0, 5};
    DispatchSystem dispatch(graph, drivers);
    assert(dispatch.requestRide("Waiting rider", 0, 1));
    assert(!dispatch.advanceTime(-1));
    assert(dispatch.advanceTime(4) && dispatch.pendingCount() == 1);

    std::stringstream state, pending;
    assert(dispatch.save(state, pending));
    DispatchSystem restored(graph, drivers);
    assert(restored.load(state, pending));
    assert(restored.currentTime() == 4 && restored.pendingCount() == 1);
    std::istringstream wrongState("4 3 0 0 0"), wrongPending("1 0 1 0 \"Waiting rider\"");
    assert(!restored.load(wrongState, wrongPending));
    assert(restored.advanceTime(8));
    assert(restored.currentTime() == 12 && restored.pendingCount() == 0);
    assert(drivers.lastTrip.wait == 5 && drivers.entries[0].busyUntil == 8);
}

void testSimulation(const WeightedGraph& graph) {
    TestDrivers drivers;
    DispatchSystem dispatch(graph, drivers);
    const int duringSimulation = dispatch.simulate();
    assert(duringSimulation > 0 && duringSimulation + dispatch.pendingCount() == 200);
    assert(dispatch.advanceTime(10000));
    assert(dispatch.assignedCount() == 200 && drivers.recorded == 200 && dispatch.pendingCount() == 0);
    std::cout << "200 simulated rides assigned. Total wait: " << dispatch.totalWaitMinutes()
              << " minutes. Total fare: " << dispatch.totalFareAmount() << '\n';
}

int main() {
    WeightedGraph graph;
    graph.addLocation("A");
    graph.addLocation("B");
    graph.addLocation("C");
    graph.addLocation("Disconnected");
    graph.addRoad(0, 1, 3);
    graph.addRoad(1, 2, 1);

    testQueue();
    testDispatch(graph);
    testClockAndPersistence(graph);
    testSimulation(graph);
    std::cout << "All simulation tests passed.\n";
}
