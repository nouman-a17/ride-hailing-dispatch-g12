
# Ride-Hailing Dispatch System

## DSA Semester Project — Group 12

**Course:** Data Structures and Algorithms
**Semester:** 3
**Programming Language:** C++17

## Group Members

| Name | Roll Number | Assigned Module |
|---|---|---|
| M. Nouman Ashraf | 2502124 | Road Engine |
| Hasnain Ali | 2502146 | Driver Management |
| Sawaira Ashfaq | 2504540 | Ride Dispatch Simulation |

## Project Overview

The Ride-Hailing Dispatch System is a console-based C++ application that simulates a ride-hailing service.

The system manages city locations, roads, drivers, ride requests, shortest routes, trip histories, surge pricing and simulation statistics.

It demonstrates the practical application of custom data structures and algorithms without using STL containers.

## Project Objectives

- Represent a city road network using a weighted graph.
- Calculate shortest routes using Dijkstra's algorithm.
- Find the nearest available driver for a ride request.
- Manage driver records using a hash table.
- Process ride requests using a FIFO queue.
- Maintain driver trip histories using linked lists.
- Calculate surge pricing, revenue and waiting times.
- Generate large road network datasets.
- Save and restore application data using text files.

## Project Modules

### Part 1: Road Engine

**Assigned Member:** M. Nouman Ashraf
**Roll Number:** 2502124

The Road Engine manages city locations and roads and provides shortest-path calculations for the dispatch system.

Features:

- Add and display city locations.
- Add weighted two-way roads.
- Display the complete road network.
- Prevent duplicate locations and roads.
- Calculate shortest paths using Dijkstra's algorithm.
- Calculate shortest distances from a source location.
- Detect disconnected locations.
- Save and load road networks.
- Generate large connected road network datasets.

Data structures:

- Weighted graph
- Adjacency list
- Custom MinHeap
- Dynamic arrays

Detailed documentation: [Road Engine Guide](ROAD_ENGINE.md)

### Part 2: Driver Management

**Assigned Member:** Hasnain Ali
**Roll Number:** 2502146

The Driver Management module maintains driver information, availability and individual trip histories.

Features:

- Register new drivers.
- Search drivers using unique driver IDs.
- Handle hash collisions using separate chaining.
- Display registered drivers.
- Update driver locations and availability.
- Maintain individual trip histories.
- Calculate driver earnings and average waiting time.
- Save and restore driver records and trip histories.
- Connect driver records with the dispatch system using DriverAdapter.

Data structures:

- Custom hash table
- Singly linked list
- Separate chaining

Detailed documentation: [Driver Management Guide](DRIVER_MODULE.md)

### Part 3: Ride Dispatch Simulation

**Assigned Member:** Sawaira Ashfaq
**Roll Number:** 2504540

The Ride Dispatch Simulation module manages ride requests and assigns available drivers using shortest-path information.

Features:

- Accept passenger ride requests.
- Store pending requests in a FIFO queue.
- Find the nearest available driver.
- Assign rides and update driver availability.
- Calculate fares using travel time and surge pricing.
- Advance the simulation clock.
- Generate and simulate 200 ride requests.
- Calculate total revenue and average waiting time.
- Save and restore pending requests and simulation state.

Data structures:

- Custom FIFO queue
- Linked nodes
- Weighted graph and MinHeap through Road Engine integration

Detailed documentation: [Simulation Guide](simulation/README.md)

## Data Structures Used

| Data Structure | Purpose |
|---|---|
| Weighted Graph | Represents city locations and roads |
| MinHeap | Supports Dijkstra's shortest-path algorithm |
| Hash Table | Stores and searches driver records |
| FIFO Queue | Stores pending ride requests |
| Singly Linked List | Maintains individual driver trip histories |

All five main data structures are implemented manually without STL containers.

## System Workflow

1. Load an existing road network or create a new one.
2. Register drivers at different city locations.
3. Accept passenger ride requests.
4. Insert requests into the FIFO queue.
5. Calculate shortest distances using Dijkstra's algorithm.
6. Select the nearest available driver.
7. Calculate waiting time, fare and surge multiplier.
8. Assign the ride and update driver information.
9. Record the trip in the driver's linked list.
10. Update simulation statistics.
11. Save application data for future use.

## Dijkstra's Algorithm

Dijkstra's algorithm calculates the shortest travel time between city locations.

1. Initialize all distances to infinity.
2. Set the source distance to zero.
3. Insert the source into the custom MinHeap.
4. Extract the location with the smallest travel cost.
5. Examine its adjacent roads.
6. Update distances when a shorter route is found.
7. Insert updated distances into the MinHeap.
8. Skip outdated heap entries.
9. Continue until the heap becomes empty.

A parent array is used to reconstruct the shortest path.

## Surge Pricing

The dispatch system calculates surge pricing based on the difference between pending requests in a pickup zone and available drivers in that zone.

The shortage is limited to a value between 0 and 4.

Surge Multiplier = 1 + (0.25 * Shortage)

Base Fare = 100 + (20 * Ride Travel Time)

Final Fare = Base Fare * Surge Multiplier

The maximum surge multiplier is 2.0.

## Time and Space Complexity

V = Number of locations
E = Number of roads
H = Number of heap entries
D = Number of drivers
T = Number of trips
Q = Number of pending requests

| Operation | Time Complexity |
|---|---|
| Add location | O(V) |
| Add road | O(V) worst case |
| Display road network | O(V + E) |
| MinHeap insertion | O(log H) amortized |
| MinHeap removal | O(log H) |
| Dijkstra's algorithm | O(V + E log(E + 1)) |
| Shortest path reconstruction | O(V) |
| Driver hash lookup | O(1 + load factor) expected, O(D) worst case |
| Queue insertion | O(1) |
| Queue removal | O(1) |
| Count requests in a zone | O(Q) |
| Append trip to linked list | O(1) |
| Display trip history | O(T) |

Graph storage requires O(V + E) space.

Driver records, trip histories and pending requests require O(D + T + Q) space, excluding the fixed hash bucket array.

Location insertion complexity assumes bounded-length location names.

## Project Structure

    RoadEngine/
    |
    |-- include/
    |   |-- DatasetGenerator.h
    |   |-- DriverAdapter.h
    |   |-- DriverHashTable.h
    |   |-- MinHeap.h
    |   |-- TripList.h
    |   |-- WeightedGraph.h
    |
    |-- src/
    |   |-- DatasetGenerator.cpp
    |   |-- DriverAdapter.cpp
    |   |-- DriverHashTable.cpp
    |   |-- MinHeap.cpp
    |   |-- TripList.cpp
    |   |-- WeightedGraph.cpp
    |   |-- main.cpp
    |
    |-- simulation/
    |   |-- DispatchSystem.h
    |   |-- DispatchSystem.cpp
    |   |-- RideQueue.h
    |   |-- RideQueue.cpp
    |   |-- SimulationTests.cpp
    |   |-- README.md
    |
    |-- RoadEngineTests.cpp
    |-- TripListTests.cpp
    |-- DriverHashTableTests.cpp
    |-- PersistenceTests.cpp
    |-- DriverAdapterTests.cpp
    |-- IntegrationTests.cpp
    |-- ROAD_ENGINE.md
    |-- DRIVER_MODULE.md
    |-- roads.txt
    |-- .gitignore
    |-- README.md

## Compilation and Execution

Requirements:

- C++17 compatible g++ compiler
- VS Code or another C++ development environment
- Terminal or PowerShell

Compile the complete application from the project root:

```powershell
g++ -std=c++17 -Wall -Wextra -Iinclude -Isimulation src/main.cpp src/WeightedGraph.cpp src/MinHeap.cpp src/DatasetGenerator.cpp src/DriverHashTable.cpp src/TripList.cpp src/DriverAdapter.cpp simulation/DispatchSystem.cpp simulation/RideQueue.cpp -o RideHailing.exe
```

Run the application:

```powershell
.\RideHailing.exe
```

## Main Menu

| Option | Function |
|---|---|
| 1 | Road Network Management |
| 2 | Driver Management |
| 3 | Request a Ride |
| 4 | Dispatch Pending Rides |
| 5 | Advance Simulation Time |
| 6 | Run 200-Ride Simulation |
| 7 | View Simulation Statistics |
| 8 | Save Complete System Data |
| 9 | Load Complete System Data |
| 0 | Save and Exit |

## Dataset Generation

The Road Engine includes an automated dataset generator.

Features:

- Generate between 2 and 1000 locations through the menu.
- Generate a user-defined number of roads.
- Generate random travel times between 1 and 30 minutes.
- Ensure connectivity between generated locations.
- Prevent duplicate roads and self-loops.
- Save generated data to generated_roads.txt.

Large dataset configuration tested:

| Description | Value |
|---|---:|
| City locations | 1000 |
| Roads | 1500 |
| Total dataset records | 2500 |

To use the generated dataset:

1. Open Road Network Management.
2. Select option 9.
3. Enter the number of locations and roads.
4. Generate the dataset.
5. Load the generated network using option 7 in a fresh system without existing driver or ride data.

## File Persistence

The application supports saving and loading complete system data.

| File | Purpose |
|---|---|
| roads.txt | Initial road network |
| generated_roads.txt | Automatically generated road network |
| saved_roads.txt | Saved active road network |
| drivers.txt | Driver records and trip histories |
| dispatch_state.txt | Simulation clock and statistics |
| pending_rides.txt | Pending ride requests |

The system validates saved data before replacing the active application state.

Invalid or missing files are handled without replacing existing in-memory data during a manual load operation.

Generated datasets, runtime persistence files, temporary testing files and compiled executables are excluded from Git tracking.

## Automated Testing

The project contains seven automated test suites.

| Test Suite | Total | Passed | Failed |
|---|---:|---:|---:|
| Road Engine | 40 | 40 | 0 |
| Trip Linked List | 22 | 22 | 0 |
| Driver Hash Table | 48 | 48 | 0 |
| File Persistence | 18 | 18 | 0 |
| Driver Adapter | 21 | 21 | 0 |
| Ride Simulation | 66 | 66 | 0 |
| Complete Integration | 22 | 22 | 0 |
| **Total** | **237** | **237** | **0** |

All 237 automated test checks passed successfully during final integration testing.

### Complete Integration Test Results

| Statistic | Result |
|---|---:|
| Total assigned rides | 202 |
| Pending rides | 0 |
| Recorded trips | 202 |
| Total revenue | 61715 |
| Average waiting time | 59.2426 minutes |

The integration test includes two initial ride requests and 200 simulated ride requests.

### Large Dataset Stress Test

A previous integrated build was tested using a road network containing 1000 locations and 1500 roads.

| Statistic | Result |
|---|---:|
| Total drivers | 5 |
| Total ride requests | 200 |
| Assigned rides | 200 |
| Pending rides | 0 |
| Available drivers at end | 5 |
| Simulation time | 20200 minutes |
| Total revenue | 456010 |
| Average waiting time | 3253.03 minutes |

The stress test demonstrates successful ride processing on a large road network. The high waiting time reflects the limited number of drivers and the synthetic workload.

## Technical Requirements

- C++17
- Custom data structure implementations
- No STL containers or algorithms
- Dynamic memory management
- File handling
- Input validation
- Menu-driven interface
- Automated dataset generation
- Automated testing
- Modular source code organization

Standard library headers used:

- iostream
- fstream
- string
- cmath
- ctime
- cstdlib

## Current Limitations

- The application uses a console-based interface.
- Road networks and ride requests are synthetic.
- Ride requests are processed using FIFO ordering.
- The simulation does not use real-time GPS or traffic information.
- Driver lookup performance depends on hash table collisions.
- Complete system saving uses multiple files and is not atomic.

## Future Improvements

- Graphical user interface.
- Real-time traffic information.
- GPS-based driver tracking.
- Improved ride scheduling strategies.
- Dynamic driver allocation.
- Database integration.

## Conclusion

The Ride-Hailing Dispatch System demonstrates the practical application of five custom data structures in an integrated real-world simulation.

The project combines shortest-path calculations, driver management, queue-based ride processing, trip history management, file persistence and large dataset generation.

The three modules work together to provide a functional ride-hailing dispatch simulation.

## Developed By

Group 12

- M. Nouman Ashraf — 2502124
- Hasnain Ali — 2502146
- Sawaira Ashfaq — 2504540
