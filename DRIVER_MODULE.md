# Driver Management Module

## Project Information

- Project: Ride-Hailing Dispatch System
- Group: 12
- Language: C++17

## Data Structures Used

### 1. Hash Table

A custom hash table with 101 buckets and separate chaining is used to store and search driver records.

Each driver contains an ID, name, current location, availability time and trip history.

### 2. Singly Linked List

Each driver has an individual linked list for storing trip history.

The linked list records request IDs, driver IDs, fares and waiting times. It also calculates total earnings and average waiting time.

### 3. File Persistence

Driver information and trip histories can be saved and loaded using file streams.

Temporary data structures protect existing records when invalid saved data is encountered.

### 4. Driver Adapter

The DriverAdapter class connects the driver hash table with the DispatchSystem interface.

It provides driver information, records assigned trips and updates driver locations and availability.

## Time Complexity

| Operation | Complexity |
|---|---|
| Driver lookup | O(1) average, O(n) worst case |
| Driver insertion | O(1) average, O(n) worst case |
| Append trip | O(1) |
| Calculate total fare | O(t) |
| Calculate average wait | O(t) |
| Retrieve driver by index | O(n) |

Here, n represents the number of drivers and t represents the number of trips belonging to a driver.

## Testing Results

| Test Suite | Passed | Failed |
|---|---:|---:|
| TripListTests | 22 | 0 |
| DriverHashTableTests | 48 | 0 |
| PersistenceTests | 18 | 0 |
| DriverAdapterTests | 21 | 0 |
| IntegrationTests | 22 | 0 |
| Total | 131 | 0 |

## Integration Results

- Simulated ride requests: 200
- Total assigned rides: 202
- Pending requests: 0
- Total revenue: 61,715
- Average waiting time: 59.2426 minutes

## Build Dependency

The DriverAdapter requires DispatchSystem.h from the
simulation module.

All modules are now integrated into the same project.
Use -Iinclude and -Isimulation when compiling the
complete application or integration tests.

See README.md for the complete application build command.

## Conclusion

The driver management module successfully integrates with the Road Engine and Dispatch System. All five required data structures work together in the tested ride-hailing simulation.