# Ride-Hailing Dispatch System

## Group 12 - Part 1: Road Engine
**Name:** M. Nouman Ashraf  
**Roll No:** 2502124  
**Course:** Data Structures and Algorithms

## Project Overview
The Road Engine is a part of the Ride-Hailing Dispatch System developed in C++. It represents city locations and roads using a weighted graph and finds the shortest route between different locations using Dijkstra's algorithm.
Road weights represent travel time in minutes.

## Features
- Add new city locations.
- Add roads between locations.
- Display all city locations.
- Find the shortest path between two locations.
- Calculate shortest distances from a selected location.
- Save and load the road network using a text file.
- Display the complete road network.
- Prevent duplicate locations and roads.
- Handle invalid inputs and disconnected locations.

## Data Structures Used

### Weighted Graph
City locations are represented as vertices, while roads are represented as weighted edges. The graph is undirected because roads connect locations in both directions.

### Adjacency List
An adjacency list stores the connected roads of each location using linked nodes. It avoids storing unnecessary connections between locations.

### MinHeap
A custom MinHeap is used as a priority queue in Dijkstra's algorithm. It allows the location with the smallest current travel cost to be processed first.

### Dynamic Arrays
Dynamic arrays store city locations, adjacency list pointers and heap entries. Their capacity can increase when more storage is required.

## Dijkstra's Algorithm
Dijkstra's algorithm calculates the shortest travel time from a source location to other reachable locations.
1. Initialize all distances to infinity.
2. Set the source distance to zero.
3. Insert the source into the MinHeap.
4. Extract the location with the minimum cost.
5. Check its connected roads and update shorter distances.
6. Insert updated distances into the MinHeap.
7. Skip outdated heap entries.
8. Repeat until the heap becomes empty.
The parent array is used to reconstruct the shortest path.

## Time and Space Complexity
V = Number of locations  
E = Number of roads  
H = Number of entries in the MinHeap
| Operation | Time Complexity |
|---|---|
| Add location | O(V) |
| Add road | O(V) worst case |
| Display locations | O(V) |
| Display road network | O(V + E) |
| MinHeap insertion | O(log H) amortized |
| MinHeap removal | O(log H) |
| Dijkstra's algorithm | O(V + E log(E + 1)) |
| Shortest path reconstruction | O(V) |
The location insertion complexity assumes bounded-length location names.
Graph storage requires O(V + E) space. Dijkstra's algorithm requires O(V + E) auxiliary space because multiple entries for the same location may exist in the heap.

## Project Structure
    RoadEngine/
    ├── include/
    │   ├── MinHeap.h
    │   └── WeightedGraph.h
    ├── src/
    │   ├── main.cpp
    │   ├── MinHeap.cpp
    │   └── WeightedGraph.cpp
    ├── RoadEngineTests.cpp
    ├── roads.txt
    ├── .gitignore
    └── README.md

## Compilation and Execution
Compile the project using a C++17 compiler:
```powershell
g++ -std=c++17 -Iinclude src/main.cpp src/WeightedGraph.cpp src/MinHeap.cpp src/DatasetGenerator.cpp -o RoadEngine.exe
```
Run the program:
```powershell
.\RoadEngine.exe
```

## Automated Testing
The RoadEngineTests.cpp file contains automated tests for the Road Engine.
The tests cover:
- Location insertion and validation.
- Duplicate location detection.
- Road insertion and validation.
- Shortest path calculation.
- Disconnected locations.
- File saving and loading.
- Invalid file handling.
- MinHeap operations.
- MinHeap stress testing with 1000 entries.
Compile the testing program:
```powershell
g++ -std=c++17 -Iinclude src/MinHeap.cpp src/WeightedGraph.cpp RoadEngineTests.cpp -o RoadEngineTests.exe
```
Run the tests:
```powershell
.\RoadEngineTests.exe
```

### Test Results
| Description | Result |
|---|---|
| Total tests | 40 |
| Passed | 40 |
| Failed | 0 |
| Success rate | 100% |
All 40 automated tests passed successfully during testing.

## Conclusion
The Road Engine provides the road network and shortest path functionality required for the Ride-Hailing Dispatch System. It uses graph traversal, dynamic memory allocation, a custom MinHeap and file handling to manage city routes efficiently.

## Automated Road Network Dataset Generator
The Road Engine supports automatic generation of large
connected road networks for testing and ride simulation.

### Features
- Generate between 2 and 1000 locations through the menu.
- Generate a user-defined number of two-way roads.
- Assign random travel times between 1 and 30 minutes.
- Ensure connectivity between all generated locations.
- Prevent duplicate roads and self-loops.
- Save generated datasets to generated_roads.txt.
- Load original or generated road networks.
- Save changes to the currently loaded network.

### How to Use
1. Select option 9 to generate a road network.
2. Enter the number of locations and roads.
3. Select option 7 to load the generated network.
4. Use options 4 and 5 to calculate shortest paths.
5. Use option 6 or 0 to save the active network.

### Dataset Testing
The generator was tested using 100 locations and 250 roads.
- Total file lines: 352
- Unique roads: 250
- Reachable locations: 100
- Existing automated tests passed: 40/40
- Original road network remained unchanged during saving.

## Architecture and Integration
For detailed information about the Road Engine architecture,
data structures, public interfaces, time complexities and
integration with other project modules, see:
[Road Engine Architecture and Integration Guide](ROAD_ENGINE.md)