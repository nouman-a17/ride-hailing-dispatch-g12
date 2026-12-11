#include "DatasetGenerator.h"
#include "WeightedGraph.h"
#include <random>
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

    random_device rd;
    mt19937 generator(rd());

    uniform_int_distribution<int> travelTime(1, 30);
    uniform_int_distribution<int> locationId(0, locations - 1);

    // Generate locations
    for (int i = 0; i < locations; i++)
    {
        graph.addLocation("Location " + to_string(i));
    }

    // Connect all locations
    int roadCount = 0;

    for (int i = 1; i < locations; i++)
    {
        uniform_int_distribution<int> previousLocation(0, i - 1);

        int from = previousLocation(generator);
        int weight = travelTime(generator);

        if (graph.addRoad(from, i, weight))
        {
            roadCount++;
        }
    }

    // Generate additional random roads
    while (roadCount < roads)
    {
        int from = locationId(generator);
        int to = locationId(generator);

        if (from == to)
        {
            continue;
        }

        int weight = travelTime(generator);

        if (graph.addRoad(from, to, weight))
        {
            roadCount++;
        }
    }

    // Save the generated road network
    return graph.save(filename);
}