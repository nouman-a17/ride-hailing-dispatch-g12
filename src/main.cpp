#include <iostream>
#include <string>
#include <cstdlib>
#include "WeightedGraph.h"
#include "DatasetGenerator.h"
using namespace std;
// Read and validate integer input
int readInt(string message, int minimum, int maximum)
{
    string input;
    while (true)
    {
        cout << message;
        if (!getline(cin, input))
        {
            throw 0;
        }
        // Remove unnecessary spaces
        if (input.find_first_not_of(" \t") != string::npos)
        {
            input =
                input.substr(input.find_first_not_of(" \t"),
                             input.find_last_not_of(" \t") - input.find_first_not_of(" \t") + 1);
        }
        int number = 0;
        bool valid = !input.empty();
        for (int i = 0; i < input.length(); i++)
        {
            if (input[i] < '0' || input[i] > '9')
            {
                valid = false;
                break;
            }
            int digit = input[i] - '0';
            // Prevent integer overflow
            if (number > maximum / 10 || (number == maximum / 10 && digit > maximum % 10))
            {
                valid = false;
                break;
            }
            number = number * 10 + digit;
        }
        if (valid && number >= minimum && number <= maximum)
            return number;
        cout << "Invalid input. Enter a number between " << minimum << " and " << maximum << ".\n";
    }
}
// Display all city locations
void displayLocations(const WeightedGraph &graph)
{
    if (graph.locationCount() == 0)
    {
        cout << "No locations available.\n";
        return;
    }
    cout << "\n--- CITY LOCATIONS ---\n";
    for (int i = 0; i < graph.locationCount(); i++)
    {
        cout << "ID: " << i << " | Name: " << graph.locationName(i) << endl;
    }
}
// Display the main menu
void displayMenu()
{
    cout << "\n====================================\n";
    cout << "       RIDE-HAILING DISPATCH\n";
    cout << "          GROUP 12 - PART 1\n";
    cout << "             ROAD ENGINE\n";
    cout << "====================================\n";
    cout << "1. Add City Location\n";
    cout << "2. Add Road\n";
    cout << "3. Display City Locations\n";
    cout << "4. Find Shortest Path\n";
    cout << "5. Calculate All Shortest Distances\n";
    cout << "6. Save Road Map\n";
    cout << "7. Load Road Map\n";
    cout << "8. Display Complete Road Network\n";
    cout << "9. Generate Road Network Dataset\n";
    cout << "0. Save and Exit\n";
    cout << "====================================\n";
}
int main()
{
    cout << "Name: M. Nouman Ashraf" << endl;
    cout << "Roll no: 2502124" << endl;
    cout << endl;
    WeightedGraph graph;
    string currentFilename = "roads.txt";
    // Automatically load previously saved data
    if (graph.load("roads.txt"))
    {
        cout << "Previous road map loaded successfully.\n";
    }
    else
    {
        cout << "Starting with an empty road map.\n";
    }
    int choice;
    try
    {
        do
        {
            displayMenu();
            choice = readInt("Enter your choice: ", 0, 9);
            switch (choice)
            {
            case 1: {
                string name;
                cout << "Enter location name: ";
                if (!getline(cin, name))
                    throw 0;
                int id = graph.addLocation(name);
                if (id == -1)
                {
                    cout << "Invalid or duplicate location.\n";
                }
                else
                {
                    cout << "Location added successfully.\n";
                    cout << "Location ID: " << id << endl;
                }
                break;
            }
            case 2: {
                if (graph.locationCount() < 2)
                {
                    cout << "Add at least two locations first.\n";
                    break;
                }
                displayLocations(graph);
                int source = readInt("Enter source location ID: ", 0, graph.locationCount() - 1);
                int destination =
                    readInt("Enter destination location ID: ", 0, graph.locationCount() - 1);
                // Prevent a location from connecting to itself
                if (source == destination)
                {
                    cout << "A location cannot be connected to itself.\n";
                    break;
                }
                int weight = readInt("Enter road weight (minutes): ", 1, WeightedGraph::INF - 1);
                if (graph.addRoad(source, destination, weight))
                {
                    cout << "Road added successfully.\n";
                }
                else
                {
                    cout << "This road already exists.\n";
                }
                break;
            }
            case 3: {
                displayLocations(graph);
                break;
            }
            case 4: {
                if (graph.locationCount() == 0)
                {
                    cout << "No locations available.\n";
                    break;
                }
                displayLocations(graph);
                int source = readInt("Enter source location ID: ", 0, graph.locationCount() - 1);
                int destination =
                    readInt("Enter destination location ID: ", 0, graph.locationCount() - 1);
                cout << "\n--- SHORTEST PATH ---\n";
                graph.printShortestPath(source, destination);
                break;
            }
            case 5: {
                int count = graph.locationCount();
                if (count == 0)
                {
                    cout << "No locations available.\n";
                    break;
                }
                displayLocations(graph);
                int source = readInt("Enter source location ID: ", 0, count - 1);
                int *distances = new int[count];
                graph.shortestDistances(source, distances);
                cout << "\n--- SHORTEST DISTANCES ---\n";
                cout << "Source: " << graph.locationName(source) << endl;
                for (int i = 0; i < count; i++)
                {
                    cout << graph.locationName(i) << ": ";
                    if (distances[i] == WeightedGraph::INF)
                    {
                        cout << "Unreachable";
                    }
                    else
                    {
                        cout << distances[i];
                    }
                    cout << endl;
                }
                delete[] distances;
                break;
            }
            case 6: {
                if (graph.save(currentFilename))
                {
                    cout << "Road map saved successfully.\n";
                    cout << "Saved to: " << currentFilename << endl;
                }
                else
                {
                    cout << "Error saving road map.\n";
                }
                break;
            }
            case 7: {
                cout << "\n--- LOAD ROAD MAP ---\n";
                cout << "1. Load Original Road Network\n";
                cout << "2. Load Generated Road Network\n";
                cout << "0. Cancel\n";
                int loadChoice = readInt("Enter your choice: ", 0, 2);
                if (loadChoice == 0)
                {
                    break;
                }
                string filename;
                if (loadChoice == 1)
                {
                    filename = "roads.txt";
                }
                else
                {
                    filename = "generated_roads.txt";
                }
                if (graph.load(filename))
                {
                    currentFilename = filename;
                    cout << "Road map loaded successfully.\n";
                    cout << "Loaded from: " << currentFilename << endl;
                }
                else
                {
                    cout << "Error loading road map.\n";
                }
                break;
            }
            case 8: {
                graph.displayRoadNetwork();
                break;
            }
            case 9: {
                cout << "\n--- DATASET GENERATOR ---\n";
                int locations = readInt("Enter number of locations: ", 2, 1000);
                int minRoads = locations - 1;
                int maxRoads = locations * (locations - 1) / 2;
                cout << "Minimum roads: " << minRoads << endl;
                cout << "Maximum roads: " << maxRoads << endl;
                int roads = readInt("Enter number of roads: ", minRoads, maxRoads);
                if (DatasetGenerator::generate(locations, roads))
                {
                    cout << "\nDataset generated successfully!\n";
                    cout << "Total locations: " << locations << endl;
                    cout << "Total roads: " << roads << endl;
                    cout << "Saved to: generated_roads.txt\n";
                }
                else
                {
                    cout << "Error generating dataset.\n";
                }
                break;
            }
            case 0: {
                if (graph.save(currentFilename))
                {
                    cout << "Road map saved successfully.\n";
                    cout << "Saved to: " << currentFilename << endl;
                }
                else
                {
                    cout << "Warning: Road map could not be saved.\n";
                }
                cout << "Exiting Road Engine...\n";
                break;
            }
            }
        } while (choice != 0);
    }
    catch (int)
    {
        cout << "\nInput ended. Exiting Road Engine.\n";
        cout << "Unsaved changes were not saved.\n";
        return 1;
    }
    return 0;
}