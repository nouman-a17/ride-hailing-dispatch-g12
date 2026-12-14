## Group 12 - Part 3: Simulation

**Sawaira Ashfaq (2504540)**

`RideQueue` uses a singly linked FIFO with constant-time enqueue, peek and dequeue. `DispatchSystem` uses the road graph to choose the available driver with the shortest route to pickup. Equal travel times favor the lower driver ID. The driver becomes available at the drop-off location after both legs.

Passenger wait includes queue time and travel to pickup. The demo fare uses 100 plus 20 per ride minute, multiplied by 1.0 plus 0.25 per excess queued request in the pickup zone, with a multiplier cap of 2.0. `simulate()` submits 200 repeatable requests by default and leaves unassigned requests in the FIFO. `advanceTime()` attempts assignments at driver availability times.

The simulation reads driver IDs, locations and availability through `DispatchDriverData`. Its `assignTrip` operation is where the driver module updates the driver by ID and appends to trip history. The test uses three in-memory drivers. The integrated application saves simulation data in
dispatch_state.txt and pending_rides.txt together with saved_roads.txt and drivers.txt. Complete system saving and loading are available through the main application menu.
Build and run the simulation tests:

```powershell
g++ -std=c++17 -Iinclude -Isimulation src/MinHeap.cpp src/WeightedGraph.cpp simulation/RideQueue.cpp simulation/DispatchSystem.cpp simulation/SimulationTests.cpp -o SimulationTests.exe
.\SimulationTests.exe
```
## Final Testing Results

| Statistic | Result |
|---|---:|
| Automated tests | 66 |
| Passed | 66 |
| Failed | 0 |
| Assigned rides | 200 |
| Total waiting time | 10314 minutes |
| Average waiting time | 51.57 minutes |
| Total fare | 59650 |