
#include "DatasetGenerator.h"
#include "WeightedGraph.h"
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

bool DatasetGenerator::generate(int locations, int roads, const string &filename)
{
    if (locations < 2)
    {
        return false;
    }

    long long maxRoads = 1LL * locations * (locations - 1) / 2;

    if (roads < locations - 1 || roads > maxRoads)
    {
        return false;
    }

    WeightedGraph graph;

    // Initialize random number generator
    srand(static_cast<unsigned int>(time(nullptr)));

    // Generate locations
    for (int i = 0; i < locations; i++)
    {
        graph.addLocation("Location " + to_string(i));
    }

    // Connect all locations
    int roadCount = 0;

    for (int i = 1; i < locations; i++)
    {
        int from = rand() % i;
        int weight = 1 + rand() % 30;

        if (graph.addRoad(from, i, weight))
        {
            roadCount++;
        }
    }

    // Generate additional random roads
    while (roadCount < roads)
    {
        int from = rand() % locations;
        int to = rand() % locations;

        if (from == to)
        {
            continue;
        }

        int weight = 1 + rand() % 30;

        if (graph.addRoad(from, to, weight))
        {
            roadCount++;
        }
    }

    // Save the generated road network
    return graph.save(filename);
}
