#include <iostream>
#include <fstream>
#include <cstdio>
#include "WeightedGraph.h"
#include "MinHeap.h"
using namespace std;
int passed = 0;
int failures = 0;
// Display the result of each test
void check(bool condition, string testName)
{
    if (condition)
    {
        cout << "[PASS] " << testName << endl;
        passed++;
    }
    else
    {
        cout << "[FAIL] " << testName << endl;
        failures++;
    }
}
int main()
{
    cout << "Name: M. Nouman Ashraf" << endl;
    cout << "Roll no: 2502124" << endl;
    cout << endl;
    cout << "====================================" << endl;
    cout << "       ROAD ENGINE TESTING" << endl;
    cout << "       GROUP 12 - PART 1" << endl;
    cout << "====================================" << endl;
    WeightedGraph g;
    // Test 1: Adding locations
    cout << "\n--- LOCATION TESTS ---\n";
    check(g.addLocation("F-8") == 0,
          "Add first location");
    check(g.addLocation("F-10") == 1,
          "Add second location");
    check(g.addLocation("G-9") == 2,
          "Add third location");
    check(g.addLocation("I-8") == 3,
          "Add fourth location");
    check(g.addLocation("F-8") == -1,
          "Reject duplicate location");
    check(g.addLocation("f-8") == -1,
          "Reject case-insensitive duplicate");
    check(g.addLocation("  F-8  ") == -1,
          "Reject duplicate with spaces");
    check(g.addLocation("") == -1,
          "Reject empty location");
    check(g.addLocation("   ") == -1,
          "Reject whitespace-only location");
    check(g.locationCount() == 4,
          "Verify location count");
    // Test 2: Adding roads
    cout << "\n--- ROAD TESTS ---\n";
    check(g.addRoad(0, 1, 12),
          "Add road F-8 to F-10");
    check(g.addRoad(0, 2, 4),
          "Add road F-8 to G-9");
    check(g.addRoad(2, 3, 3),
          "Add road G-9 to I-8");
    check(g.addRoad(1, 3, 9),
          "Add road F-10 to I-8");
    check(!g.addRoad(0, 1, 12),
          "Reject duplicate road");
    check(!g.addRoad(1, 0, 12),
          "Reject reverse duplicate road");
    check(!g.addRoad(0, 0, 5),
          "Reject self-connecting road");
    check(!g.addRoad(0, 3, -1),
          "Reject negative road weight");
    check(!g.addRoad(0, 3, 0),
          "Reject zero road weight");
    check(!g.addRoad(-1, 2, 5),
          "Reject negative location ID");
    check(!g.addRoad(0, 100, 5),
          "Reject nonexistent location ID");
    // Test 3: Dijkstra's algorithm
    cout << "\n--- SHORTEST PATH TESTS ---\n";
    check(g.printShortestPath(0, 3) == 7,
          "Shortest path from F-8 to I-8");
    check(g.printShortestPath(3, 0) == 7,
          "Shortest path in reverse direction");
    check(g.printShortestPath(0, 0) == 0,
          "Shortest path to same location");
    g.addLocation("Disconnected");
    check(g.printShortestPath(0, 4) == -1,
          "Detect disconnected location");
    // Test 4: File handling
    cout << "\n--- FILE HANDLING TESTS ---\n";
    const string testFile = "roadengine_test_map.txt";
    const string corruptFile = "roadengine_test_corrupt.txt";
    check(g.save(testFile),
          "Save test road map");
    WeightedGraph restored;
    check(restored.load(testFile),
          "Load saved test road map");
    check(restored.locationCount() == 5,
          "Verify restored location count");
    check(restored.printShortestPath(0, 3) == 7,
          "Verify restored shortest path");
    // Create an invalid road map
    ofstream badFile(corruptFile);
    badFile << "Invalid road map data\n";
    badFile.close();
    check(!restored.load(corruptFile),
          "Reject corrupted road map");
    check(restored.locationCount() == 5,
          "Preserve graph after failed loading");
    check(restored.printShortestPath(0, 3) == 7,
          "Preserve roads after failed loading");
    // Remove temporary testing files
    remove(testFile.c_str());
    remove(corruptFile.c_str());
    // Test 5: MinHeap
    cout << "\n--- MINHEAP TESTS ---\n";
    MinHeap h;
    HeapEntry e;
    check(h.empty(),
          "New MinHeap is empty");
    check(!h.pop(e),
          "Reject pop from empty heap");
    h.push(1, 30);
    h.push(2, 10);
    h.push(3, 20);
    check(h.pop(e) && e.cost == 10 && e.vertex == 2,
          "Extract minimum element");
    check(h.pop(e) && e.cost == 20 && e.vertex == 3,
          "Extract second minimum");
    check(h.pop(e) && e.cost == 30 && e.vertex == 1,
          "Extract remaining element");
    check(h.empty(),
          "Heap becomes empty");
    // Stress testing with 1000 entries
    for (int i = 1000; i >= 1; i--)
    {
        h.push(i, i);
    }
    bool correctOrder = true;
    for (int i = 1; i <= 1000; i++)
    {
        if (!h.pop(e) || e.cost != i || e.vertex != i)
        {
            correctOrder = false;
            break;
        }
    }
    check(correctOrder,
          "MinHeap stress test with 1000 entries");
    check(h.empty(),
          "Heap empty after stress test");
    // Final testing summary
    cout << "\n====================================\n";
    cout << "          TEST SUMMARY\n";
    cout << "====================================\n";
    cout << "Total tests: " << passed + failures << endl;
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failures << endl;
    if (failures == 0)
    {
        cout << "All tests passed successfully!" << endl;
    }
    else
    {
        cout << "Some tests failed." << endl;
    }
    return failures == 0 ? 0 : 1;
}