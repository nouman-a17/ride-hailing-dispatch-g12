# Road Engine - Architecture and Integration Guide

## Project Information
- Project: Ride-Hailing Dispatch System
- Group: 12
- Module: Part 1 - Road Engine
- Developer: M. Nouman Ashraf
- Roll Number: 2502124
- Language: C++17

## 1. Overview
The Road Engine manages city locations, road connections and travel
times for the Ride-Hailing Dispatch System.
It uses a weighted undirected graph to represent the road network
and Dijkstra's algorithm to calculate the shortest routes between
locations.
Other modules can use the Road Engine to calculate travel times,
find routes and assist in selecting nearby drivers.

## 2. System Architecture
The Road Engine consists of four main components:

### WeightedGraph
Responsible for:
- Storing city locations.
- Maintaining road connections.
- Validating locations and roads.
- Calculating shortest paths.
- Saving and loading road networks.
- Displaying the complete road network.

The graph uses linked-list adjacency lists and dynamic arrays.
Each two-way road is stored in both directions.

### MinHeap
A custom binary min-heap implemented using a dynamic array.
It allows Dijkstra's algorithm to process locations according
to their minimum current travel cost.
The heap automatically increases its capacity when required.

### DatasetGenerator
Responsible for generating random connected road networks.
It creates the requested number of locations, connects every
location to the network and then adds additional random roads.
Road travel times range from 1 to 30 minutes.
Duplicate roads and self-connecting roads are not allowed.

### Main Program
Provides an interactive menu for accessing Road Engine features,
generating datasets and managing saved road networks.

## 3. Component Relationships
```mermaid
flowchart TD
    A[Main Program] --> B[WeightedGraph]
    A --> C[DatasetGenerator]
    C --> B
    B --> D[Dijkstra Algorithm]
    D --> E[MinHeap]
    B --> F[Road Network Files]
    G[Other Project Modules] --> B
```

## 4. Data Structures
| Data Structure | Purpose |
| --- | --- |
| Dynamic Array | Stores city locations |
| Linked List | Stores connected roads |
| Adjacency List | Represents the road network |
| Weighted Graph | Represents locations and travel times |
| Binary Min-Heap | Supports Dijkstra's algorithm |
| Parent Array | Reconstructs shortest paths |
| Distance Array | Stores minimum travel costs |

## 5. WeightedGraph Interface
| Function | Description |
| --- | --- |
| addLocation(name) | Adds a location and returns its ID, or -1 on failure |
| addRoad(u, v, weight) | Adds a two-way road and returns success or failure |
| locationCount() | Returns the total number of locations |
| locationName(id) | Returns the location name or an empty string for an invalid ID |
| shortestDistances(src, dist) | Calculates minimum distances from a source |
| printShortestPath(src, dst) | Displays the shortest path and returns its cost, or -1 if unavailable |
| displayRoadNetwork() | Displays locations and connected roads |
| save(path) | Saves the road network to a file |
| load(path) | Loads a road network from a file |

Location IDs start from 0.

WeightedGraph::INF represents an unreachable location or a
distance outside the supported range.

Its value is 1000000000.

## 6. MinHeap Interface
| Function | Description |
| --- | --- |
| push(vertex, cost) | Inserts a location and its travel cost |
| pop(outEntry) | Removes the minimum-cost entry and returns success or failure |
| empty() | Checks whether the heap is empty |

The HeapEntry structure contains a vertex ID and its cost.

## 7. DatasetGenerator Interface
The dataset generator provides the following static function:
```cpp
static bool generate(
    int locations,
    int roads,
    const std::string& filename = "generated_roads.txt"
);
```
For a connected network containing V locations, the minimum
number of roads is V - 1.
The maximum number of unique two-way roads is:
V * (V - 1) / 2
The generator returns false for invalid location or road counts
or when saving fails.

## 8. Time and Space Complexity

Let:

- V = Number of locations
- E = Number of unique two-way roads
- H = Number of heap entries
- L = Maximum location name length

| Operation | Time Complexity |
| --- | --- |
| Add location | O((V + 1) * L) |
| Add road | O(1 + degree(u)) |
| Get location count | O(1) |
| Get location name | O(L) |
| Heap insertion | O(log H) amortized |
| Heap removal | O(log H) |
| Check empty heap | O(1) |
| Dijkstra's algorithm | O(V + E log(E + 1)) |
| Shortest path reconstruction | O(V), excluding name output |
| Display road network | O(V + E), excluding name output |
| Save road network | O(V + E), excluding name output |

Graph storage requires O(V + E) space, excluding location
name storage.

Dijkstra's algorithm requires O(V + E) auxiliary space in
the worst case because multiple entries for a location may
exist in the heap.

Heap insertion may require O(H) time during array resizing.

File loading also includes location and road validation costs.

## 9. Road Network File Format
Road networks are stored in plain text files.
The format contains:
1. Number of locations.
2. Location names, one per line.
3. Number of unique roads.
4. Road records containing source ID, destination ID and weight.

Example:
```text
3
F-8
G-9
I-8
3
0 1 4
1 2 3
0 2 12
```
This represents three locations connected by three two-way roads.
The shortest travel time from F-8 to I-8 is 7 minutes through G-9.
The original network is stored in roads.txt.
Generated networks are stored separately in generated_roads.txt.
The generated file is excluded from Git because it can be
recreated using the dataset generator.

## 10. Integration with Other Modules
Other project members can include WeightedGraph.h in their
modules to access Road Engine functionality.

### Loading the Road Network
```cpp
#include "WeightedGraph.h"
#include <iostream>
int main()
{
    WeightedGraph graph;
    if (!graph.load("roads.txt"))
    {
        std::cout << "Failed to load road network.\n";
        return 1;
    }
    std::cout << "Locations: "
              << graph.locationCount() << '\n';

    return 0;
}
```
### Calculating Travel Time
The shortestDistances function can calculate travel times
without printing a route.
```cpp
int source = 0;
int destination = 2;
if (source >= 0 && source < graph.locationCount() &&
    destination >= 0 && destination < graph.locationCount())
{
    int* distances = new int[graph.locationCount()];
    graph.shortestDistances(source, distances);
    if (distances[destination] != WeightedGraph::INF)
    {
        std::cout << "Travel time: "
                  << distances[destination] << " minutes\n";
    }
    else
    {
        std::cout << "No route available.\n";
    }

    delete[] distances;
}
```
This functionality can help the driver dispatch module compare
the travel times of available drivers.

### Displaying a Shortest Route
```cpp
int distance = graph.printShortestPath(0, 2);
if (distance == -1)
{
    std::cout << "Route unavailable.\n";
}
```
### Generating a Test Dataset
```cpp
#include "DatasetGenerator.h"
bool success = DatasetGenerator::generate(
    100,
    250,
    "generated_roads.txt"
);
```
This generates a connected network containing 100 locations
and 250 unique two-way roads.

## 11. Integration Requirements
- Use the same location IDs across all project modules.
- Validate location IDs before calculating distances.
- Allocate the distance array according to locationCount().
- Check for INF before using a calculated travel time.
- Check the return value of file operations.
- Pass WeightedGraph objects by reference when sharing them.
- Do not compile multiple files containing main() together.
- Use the same road network dataset across integrated modules.


## 12. Compilation
The Road Engine is now integrated into the complete
Ride-Hailing Dispatch System.
Compile the complete application:
```powershell
g++ -std=c++17 -Wall -Wextra -Iinclude -Isimulation src/main.cpp src/WeightedGraph.cpp src/MinHeap.cpp src/DatasetGenerator.cpp src/DriverHashTable.cpp src/TripList.cpp src/DriverAdapter.cpp simulation/DispatchSystem.cpp simulation/RideQueue.cpp -o RideHailing.exe
```
Run the application:
```powershell
.\RideHailing.exe
```
Select option 1 from the main menu to access the Road Engine.
To compile the individual Road Engine tests:
```powershell
g++ -std=c++17 -Wall -Wextra -Iinclude RoadEngineTests.cpp src/WeightedGraph.cpp src/MinHeap.cpp -o RoadEngineTests.exe
```
Run the tests:
```powershell
.\RoadEngineTests.exe
```

## 13. Testing
The Road Engine has been tested using 40 automated tests
covering location management, road validation, shortest paths,
file handling and MinHeap operations.
All 40 automated tests passed.
The dataset generator was separately tested using:
- 100 generated locations.
- 250 unique two-way roads.
- Shortest path calculations.
- Reachability of all locations from location 0.
- Saving and loading generated datasets.
- Preservation of the original road network.

## 14. Current Limitations
- Roads are undirected.
- Road weights must be positive.
- Traffic conditions are not updated dynamically.
- Generated datasets use synthetic locations.
- Dense random networks may take longer to generate.
- The file loader supports up to 100000 locations.
- Distances equal to or greater than INF are not represented
  as valid shortest distances.
- Location and road validation use linear searches.

## 15. Conclusion
The Road Engine provides the road network and shortest-path
functionality required by the Ride-Hailing Dispatch System.
Its modular design allows other project components to use
location information and travel times without implementing
their own graph or shortest-path algorithms.