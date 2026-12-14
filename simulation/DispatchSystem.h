#ifndef DISPATCH_SYSTEM_H
#define DISPATCH_SYSTEM_H

#include "RideQueue.h"

class WeightedGraph;

struct DispatchDriver {
    int id;
    int location;
    int busyUntil;
};

struct DispatchTrip {
    int driverId;
    int requestId;
    double fare;
    int wait;
};

class DispatchDriverData {
public:
    virtual ~DispatchDriverData() = default;
    virtual int driverCount() const = 0;
    virtual DispatchDriver driverAt(int index) const = 0;

    // Record the trip and update the driver by ID, or leave both unchanged.
    virtual bool assignTrip(const DispatchTrip& trip, int drop, int busyUntil) = 0;
};

class DispatchSystem {
public:
    DispatchSystem(const WeightedGraph& graph, DispatchDriverData& drivers);

    bool requestRide(const std::string& rider, int pickup, int drop);
    int dispatchPending();
    bool advanceTime(int minutes);
    int simulate(int requestCount = 200);
    double surgeMultiplier(int zone) const;

    bool save(std::ostream& state, std::ostream& pending) const;
    bool load(std::istream& state, std::istream& pending);
    int currentTime() const { return now; }
    int pendingCount() const { return requests.size(); }
    int assignedCount() const { return assigned; }
    long long totalWaitMinutes() const { return totalWait; }
    double totalFareAmount() const { return totalFare; }

private:
    bool validLocation(int id) const;

    const WeightedGraph& graph;
    DispatchDriverData& drivers;
    RideQueue requests;
    int now = 0;
    int nextId = 1;
    int assigned = 0;
    long long totalWait = 0;
    double totalFare = 0.0;
};

#endif
