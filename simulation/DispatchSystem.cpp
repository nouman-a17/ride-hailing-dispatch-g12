#include "DispatchSystem.h"
#include "WeightedGraph.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <istream>
#include <limits>
#include <memory>
#include <ostream>
#include <random>

DispatchSystem::DispatchSystem(const WeightedGraph& graph, DispatchDriverData& drivers)
    : graph(graph), drivers(drivers) {}

bool DispatchSystem::validLocation(int id) const {
    return id >= 0 && id < graph.locationCount();
}

bool DispatchSystem::requestRide(const std::string& rider, int pickup, int drop) {
    if (!validLocation(pickup) || !validLocation(drop) || pickup == drop
        || rider.find_first_not_of(" \t\r\n") == std::string::npos
        || rider.find_first_of("\r\n") != std::string::npos
        || nextId == std::numeric_limits<int>::max()) {
        return false;
    }

    auto distances = std::make_unique<int[]>(graph.locationCount());
    graph.shortestDistances(pickup, distances.get());
    if (distances[drop] == WeightedGraph::INF) {
        return false;
    }

    requests.enqueue({nextId, rider, pickup, drop, now});
    ++nextId;
    return true;
}

double DispatchSystem::surgeMultiplier(int zone) const {
    int available = 0;
    for (int i = 0; i < drivers.driverCount(); ++i) {
        const DispatchDriver driver = drivers.driverAt(i);
        if (driver.location == zone && driver.busyUntil <= now) {
            ++available;
        }
    }
    const int shortage = std::clamp(requests.countInZone(zone) - available, 0, 4);
    return 1.0 + 0.25 * shortage;
}

int DispatchSystem::dispatchPending() {
    RideRequest request{};
    if (!requests.peek(request)) {
        return 0;
    }

    auto distances = std::make_unique<int[]>(graph.locationCount());
    int dispatched = 0;
    do {
        if (!validLocation(request.pickup) || !validLocation(request.drop)) {
            break;
        }
        graph.shortestDistances(request.pickup, distances.get());
        const int rideMinutes = distances[request.drop];
        if (rideMinutes == WeightedGraph::INF || request.requestedAt > now) {
            break;
        }

        DispatchDriver best{};
        int pickupMinutes = WeightedGraph::INF;
        const int remainingTime = std::numeric_limits<int>::max() - now;
        for (int i = 0; i < drivers.driverCount(); ++i) {
            const DispatchDriver driver = drivers.driverAt(i);
            if (driver.busyUntil > now || !validLocation(driver.location)) {
                continue;
            }
            const int travel = distances[driver.location];
            if (travel == WeightedGraph::INF || travel > remainingTime - rideMinutes) {
                continue;
            }
            if (travel < pickupMinutes || (travel == pickupMinutes && driver.id < best.id)) {
                best = driver;
                pickupMinutes = travel;
            }
        }
        if (pickupMinutes == WeightedGraph::INF) {
            break;
        }

        const int wait = now - request.requestedAt + pickupMinutes;
        const double fare = (100.0 + 20.0 * rideMinutes) * surgeMultiplier(request.pickup);
        const DispatchTrip trip{best.id, request.id, fare, wait};
        if (!drivers.assignTrip(trip, request.drop, now + pickupMinutes + rideMinutes)) {
            break;
        }
        requests.popFront();
        ++dispatched;
        ++assigned;
        totalFare += fare;
        totalWait += wait;
    } while (requests.peek(request));
    return dispatched;
}

bool DispatchSystem::advanceTime(int minutes) {
    if (minutes < 0 || minutes > std::numeric_limits<int>::max() - now) {
        return false;
    }

    const int target = now + minutes;
    dispatchPending();
    while (now < target && requests.size() > 0) {
        int next = target;
        for (int i = 0; i < drivers.driverCount(); ++i) {
            const int available = drivers.driverAt(i).busyUntil;
            if (available > now && available < next) {
                next = available;
            }
        }
        now = next;
        dispatchPending();
    }
    now = target;
    return true;
}

int DispatchSystem::simulate(int requestCount) {
    const int locations = graph.locationCount();
    if (requestCount <= 0 || locations < 2) {
        return 0;
    }

    const int assignedBefore = assigned;
    auto distances = std::make_unique<int[]>(locations);
    std::mt19937 random(12);
    std::uniform_int_distribution<int> location(0, locations - 1);

    for (int i = 0; i < requestCount && now < std::numeric_limits<int>::max()
         && nextId < std::numeric_limits<int>::max(); ++i) {
        int pickup = location(random);
        int drop = -1;
        for (int tries = 0; tries < locations && drop == -1; ++tries) {
            graph.shortestDistances(pickup, distances.get());
            int candidate = location(random);
            for (int j = 0; j < locations; ++j) {
                if (candidate != pickup && distances[candidate] != WeightedGraph::INF) {
                    drop = candidate;
                    break;
                }
                candidate = (candidate + 1) % locations;
            }
            if (drop == -1) {
                pickup = (pickup + 1) % locations;
            }
        }
        if (drop == -1) {
            break;
        }
        requests.enqueue({nextId, "Simulated rider " + std::to_string(nextId), pickup, drop, now});
        ++nextId;
        advanceTime(1);
    }
    return assigned - assignedBefore;
}

bool DispatchSystem::save(std::ostream& state, std::ostream& pending) const {
    state << now << ' ' << nextId << ' ' << assigned << ' ' << totalWait << ' '
          << std::setprecision(std::numeric_limits<double>::max_digits10) << totalFare << '\n';
    return state && requests.save(pending);
}

bool DispatchSystem::load(std::istream& state, std::istream& pending) {
    int savedTime, savedNextId, savedAssigned;
    long long savedWait;
    double savedFare;
    if (!(state >> savedTime >> savedNextId >> savedAssigned >> savedWait >> savedFare)
        || savedTime < 0 || savedNextId < 1 || savedAssigned < 0 || savedAssigned >= savedNextId
        || savedWait < 0 || !std::isfinite(savedFare) || savedFare < 0) {
        return false;
    }
    state >> std::ws;
    if (!state.eof() || state.bad()) {
        return false;
    }

    RideQueue savedRequests;
    if (!savedRequests.load(pending) || savedRequests.size() != savedNextId - 1 - savedAssigned) {
        return false;
    }
    int expectedId = savedAssigned + 1;
    for (const auto* node = savedRequests.front; node != nullptr; node = node->next) {
        const RideRequest& request = node->data;
        if (request.id != expectedId++ || request.requestedAt > savedTime
            || !validLocation(request.pickup) || !validLocation(request.drop)
            || request.pickup == request.drop) {
            return false;
        }
    }

    requests.swap(savedRequests);
    now = savedTime;
    nextId = savedNextId;
    assigned = savedAssigned;
    totalWait = savedWait;
    totalFare = savedFare;
    return true;
}
