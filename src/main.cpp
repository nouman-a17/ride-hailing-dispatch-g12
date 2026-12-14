#include <iostream>
#include <string>
#include <cstdlib>
#include <fstream>
#include "WeightedGraph.h"
#include "DatasetGenerator.h"
#include "DriverHashTable.h"
#include "TripList.h"
#include "DriverAdapter.h"
#include "DispatchSystem.h"
using namespace std;
struct ApplicationState
{
    WeightedGraph graph;
    DriverHashTable drivers;
    DriverAdapter adapter;
    DispatchSystem dispatch;
    ApplicationState() : adapter(drivers), dispatch(graph, adapter)
    {
    }
};
bool saveSystem(const ApplicationState &app)
{
    if (!app.graph.save("saved_roads.txt"))
    {
        return false;
    }
    ofstream driverFile("drivers.txt");
    ofstream stateFile("dispatch_state.txt");
    ofstream pendingFile("pending_rides.txt");
    if (!driverFile || !stateFile || !pendingFile)
    {
        return false;
    }
    bool driversSaved = app.drivers.save(driverFile);
    bool dispatchSaved = app.dispatch.save(stateFile, pendingFile);
    driverFile.close();
    stateFile.close();
    pendingFile.close();
    return driversSaved && dispatchSaved && !driverFile.fail() && !stateFile.fail() &&
           !pendingFile.fail();
}
bool loadSystem(ApplicationState *&app)
{
    ApplicationState *temporary = new ApplicationState;
    ifstream driverFile("drivers.txt");
    ifstream stateFile("dispatch_state.txt");
    ifstream pendingFile("pending_rides.txt");
    if (!driverFile || !stateFile || !pendingFile || !temporary->graph.load("saved_roads.txt") ||
        !temporary->drivers.load(driverFile) || !temporary->dispatch.load(stateFile, pendingFile))
    {
        delete temporary;
        return false;
    }
    driverFile >> ws;
    if (!driverFile.eof() || driverFile.bad())
    {
        delete temporary;
        return false;
    }
    long long totalTrips = 0;
    for (int i = 0; i < temporary->drivers.driverCount(); i++)
    {
        const Driver *driver = temporary->drivers.driverAt(i);
        if (driver == nullptr || driver->location < 0 ||
            driver->location >= temporary->graph.locationCount())
        {
            delete temporary;
            return false;
        }
        totalTrips += driver->history.tripCount();
    }
    if (totalTrips != temporary->dispatch.assignedCount())
    {
        delete temporary;
        return false;
    }
    delete app;
    app = temporary;
    return true;
}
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
        for (std::string::size_type i = 0; i < input.length(); i++)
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
void displayStatistics(const DispatchSystem &dispatch, const DriverHashTable &drivers)
{
    cout << "\n====================================\n";
    cout << "       SIMULATION STATISTICS\n";
    cout << "====================================\n";
    int assigned = dispatch.assignedCount();
    int pending = dispatch.pendingCount();
    int available = 0;
    int busy = 0;
    for (int i = 0; i < drivers.driverCount(); i++)
    {
        const Driver *driver = drivers.driverAt(i);
        if (driver->busyUntil <= dispatch.currentTime())
            available++;
        else
            busy++;
    }
    double averageWait = 0.0;
    if (assigned > 0)
    {
        averageWait = static_cast<double>(dispatch.totalWaitMinutes()) / assigned;
    }
    cout << "Simulation Time: " << dispatch.currentTime() << " minutes\n";
    cout << "Total Drivers: " << drivers.driverCount() << endl;
    cout << "Available Drivers: " << available << endl;
    cout << "Busy Drivers: " << busy << endl;
    cout << "Total Ride Requests: " << assigned + pending << endl;
    cout << "Assigned Rides: " << assigned << endl;
    cout << "Pending Rides: " << pending << endl;
    cout << "Total Revenue: " << dispatch.totalFareAmount() << endl;
    cout << "Average Waiting Time: " << averageWait << " minutes\n";
    cout << "====================================\n";
}
void driverMenu(WeightedGraph &graph, DriverHashTable &drivers, const DispatchSystem &dispatch)
{
    int choice;
    do
    {
        cout << "\n====================================\n";
        cout << "         DRIVER MANAGEMENT\n";
        cout << "====================================\n";
        cout << "1. Register Driver\n";
        cout << "2. Search Driver by ID\n";
        cout << "3. Display All Drivers\n";
        cout << "4. View Driver Trip History\n";
        cout << "0. Return to Main Menu\n";
        choice = readInt("Enter your choice: ", 0, 4);
        switch (choice)
        {
        case 1: {
            if (graph.locationCount() == 0)
            {
                cout << "Add city locations first.\n";
                break;
            }
            int id = readInt("Enter driver ID: ", 1, 2147483647);
            string name;
            cout << "Enter driver name: ";
            if (!getline(cin, name))
                throw 0;
            displayLocations(graph);
            int location = readInt("Enter driver location ID: ", 0, graph.locationCount() - 1);
            if (drivers.addDriver(id, name, location))
                cout << "Driver registered successfully.\n";
            else
                cout << "Invalid or duplicate driver.\n";
            break;
        }
        case 2: {
            int id = readInt("Enter driver ID: ", 1, 2147483647);
            const Driver *driver = drivers.searchDriver(id);
            if (driver == nullptr)
            {
                cout << "Driver not found.\n";
                break;
            }
            cout << "\nDriver ID: " << driver->id << endl;
            cout << "Name: " << driver->name << endl;
            cout << "Location: " << graph.locationName(driver->location) << endl;
            cout << "Status: ";
            if (driver->busyUntil <= dispatch.currentTime())
                cout << "Available\n";
            else
                cout << "Busy\n";
            cout << "Total Trips: " << driver->history.tripCount() << endl;
            break;
        }
        case 3: {
            drivers.displayDrivers();
            break;
        }
        case 4: {
            int id = readInt("Enter driver ID: ", 1, 2147483647);
            const Driver *driver = drivers.searchDriver(id);
            if (driver == nullptr)
            {
                cout << "Driver not found.\n";
                break;
            }
            cout << "\nTrip History of " << driver->name << endl;
            driver->history.displayTrips();
            cout << "Total Trips: " << driver->history.tripCount() << endl;
            cout << "Total Earnings: " << driver->history.totalFare() << endl;
            cout << "Average Waiting Time: " << driver->history.averageWait() << " minutes\n";
            break;
        }
        case 0:
            break;
        }
    } while (choice != 0);
}
// Display the main menu
void displayRoadMenu()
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
    cout << "0. Return to Main Menu\n";
    cout << "====================================\n";
}
void roadMenu(WeightedGraph &graph, const DriverHashTable &drivers, const DispatchSystem &dispatch)
{
    string currentFilename = "roads.txt";
    int choice;
    try
    {
        do
        {
            displayRoadMenu();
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
                if (!drivers.isEmpty() || dispatch.pendingCount() > 0 ||
                    dispatch.assignedCount() > 0)
                {
                    cout << "Cannot replace the road network while "
                         << "driver or ride data exists.\n";
                    break;
                }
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
                cout << "Returning to Main Menu...\n";
                break;
            }
            }
        } while (choice != 0);
    }
    catch (int)
    {
        throw;
    }
}
void displayMainMenu()
{
    cout << "\n========================================\n";
    cout << "     RIDE-HAILING DISPATCH SYSTEM\n";
    cout << "           GROUP 12 - DSA\n";
    cout << "========================================\n";
    cout << "1. Road Network Management\n";
    cout << "2. Driver Management\n";
    cout << "3. Request a Ride\n";
    cout << "4. Dispatch Pending Rides\n";
    cout << "5. Advance Simulation Time\n";
    cout << "6. Run 200-Ride Simulation\n";
    cout << "7. View Simulation Statistics\n";
    cout << "8. Save Complete System Data\n";
    cout << "9. Load Complete System Data\n";
    cout << "0. Save and Exit\n";
    cout << "========================================\n";
}
int main()
{
    cout << "========================================\n";
    cout << "       DSA SEMESTER PROJECT\n";
    cout << "             GROUP 12\n";
    cout << "========================================\n";
    cout << "M. Nouman Ashraf - 2502124\n";
    cout << "Hasnain Ali      - 2502146\n";
    cout << "Sawaira Ashfaq   - 2504540\n";
    ApplicationState *app = new ApplicationState;
    if (loadSystem(app))
    {
        cout << "\nSaved system data loaded successfully.\n";
    }
    else
    {
        cout << "\nNo valid complete system data loaded.\n";
        if (app->graph.load("roads.txt"))
            cout << "Road network loaded successfully.\n";
        else
            cout << "Starting with an empty road network.\n";
    }
    int choice;
    try
    {
        do
        {
            WeightedGraph &graph = app->graph;
            DriverHashTable &drivers = app->drivers;
            DispatchSystem &dispatch = app->dispatch;
            displayMainMenu();
            choice = readInt("Enter your choice: ", 0, 9);
            switch (choice)
            {
            case 1: {
                roadMenu(graph, drivers, dispatch);
                break;
            }
            case 2: {
                driverMenu(graph, drivers, dispatch);
                break;
            }
            case 3: {
                if (graph.locationCount() < 2)
                {
                    cout << "Add at least two locations first.\n";
                    break;
                }
                string rider;
                cout << "Enter rider name: ";
                if (!getline(cin, rider))
                    throw 0;
                displayLocations(graph);
                int pickup = readInt("Enter pickup location ID: ", 0, graph.locationCount() - 1);
                int drop = readInt("Enter destination location ID: ", 0, graph.locationCount() - 1);
                if (dispatch.requestRide(rider, pickup, drop))
                    cout << "Ride request added to queue.\n";
                else
                    cout << "Invalid or unreachable ride request.\n";
                break;
            }
            case 4: {
                int assigned = dispatch.dispatchPending();
                cout << "Rides assigned: " << assigned << endl;
                cout << "Pending rides: " << dispatch.pendingCount() << endl;
                break;
            }
            case 5: {
                int minutes = readInt("Enter minutes to advance: ", 1, 1000000);
                if (dispatch.advanceTime(minutes))
                {
                    cout << "Simulation time advanced.\n";
                    cout << "Current time: " << dispatch.currentTime() << " minutes\n";
                }
                else
                {
                    cout << "Unable to advance time.\n";
                }
                break;
            }
            case 6: {
                if (graph.locationCount() < 2 || drivers.isEmpty())
                {
                    cout << "Register drivers and locations first.\n";
                    break;
                }
                cout << "\nRunning 200-ride simulation...\n";
                int before = dispatch.assignedCount() + dispatch.pendingCount();
                int assigned = dispatch.simulate(200);
                int after = dispatch.assignedCount() + dispatch.pendingCount();
                cout << "New requests generated: " << after - before << endl;
                cout << "Rides assigned during simulation: " << assigned << endl;
                displayStatistics(dispatch, drivers);
                break;
            }
            case 7: {
                displayStatistics(dispatch, drivers);
                break;
            }
            case 8: {
                if (saveSystem(*app))
                {
                    cout << "Complete system data saved successfully.\n";
                }
                else
                {
                    cout << "Error saving system data.\n";
                }
                break;
            }
            case 9: {
                cout << "Loading will replace current unsaved data.\n";
                int confirm = readInt("Enter 1 to confirm or 0 to cancel: ", 0, 1);
                if (confirm == 0)
                {
                    cout << "Loading cancelled.\n";
                    break;
                }
                if (loadSystem(app))
                {
                    cout << "Complete system data loaded successfully.\n";
                }
                else
                {
                    cout << "Error loading system data.\n";
                    cout << "Current application data preserved.\n";
                }
                break;
            }
            case 0: {
                if (saveSystem(*app))
                {
                    cout << "Complete system data saved successfully.\n";
                    cout << "Exiting Ride-Hailing System...\n";
                }
                else
                {
                    cout << "Unable to save system data.\n";
                    cout << "Returning to Main Menu.\n";
                    choice = -1;
                }
                break;
            }
            }
        } while (choice != 0);
    }
    catch (int)
    {
        cout << "\nInput ended. Exiting application.\n";
        delete app;
        return 1;
    }
    delete app;
    return 0;
}