#include "DriverHashTable.h"
#include <iostream>
using namespace std;
DriverHashTable::DriverHashTable()
{
    count = 0;
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        table[i] = nullptr;
    }
}
DriverHashTable::~DriverHashTable()
{
    clear();
}
int DriverHashTable::hashFunction(int id) const
{
    return id % TABLE_SIZE;
}
bool DriverHashTable::addDriver(int id, const string &name, int location)
{
    if (id <= 0 || location < 0 || name.find_first_not_of(" \t\r\n") == string::npos ||
        name.find_first_of("\r\n") != string::npos)
    {
        return false;
    }
    if (searchDriver(id) != nullptr)
    {
        return false;
    }
    int index = hashFunction(id);
    DriverNode *newNode = new DriverNode{};
    newNode->data.id = id;
    newNode->data.name = name;
    newNode->data.location = location;
    newNode->data.busyUntil = 0;
    newNode->next = table[index];
    table[index] = newNode;
    count++;
    return true;
}
Driver *DriverHashTable::searchDriver(int id)
{
    if (id <= 0)
    {
        return nullptr;
    }
    int index = hashFunction(id);
    DriverNode *current = table[index];
    while (current != nullptr)
    {
        if (current->data.id == id)
        {
            return &current->data;
        }
        current = current->next;
    }
    return nullptr;
}
const Driver *DriverHashTable::searchDriver(int id) const
{
    if (id <= 0)
    {
        return nullptr;
    }
    int index = hashFunction(id);
    const DriverNode *current = table[index];
    while (current != nullptr)
    {
        if (current->data.id == id)
        {
            return &current->data;
        }
        current = current->next;
    }
    return nullptr;
}
bool DriverHashTable::updateDriver(int id, int location, int busyUntil)
{
    if (location < 0 || busyUntil < 0)
    {
        return false;
    }
    Driver *driver = searchDriver(id);
    if (driver == nullptr)
    {
        return false;
    }
    driver->location = location;
    driver->busyUntil = busyUntil;
    return true;
}
bool DriverHashTable::addTrip(int driverId, const Trip &trip)
{
    Driver *driver = searchDriver(driverId);
    if (driver == nullptr || trip.driverId != driverId)
    {
        return false;
    }
    return driver->history.addTrip(trip);
}
Driver *DriverHashTable::driverAt(int index)
{
    if (index < 0 || index >= count)
    {
        return nullptr;
    }
    int position = 0;
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        DriverNode *current = table[i];
        while (current != nullptr)
        {
            if (position == index)
            {
                return &current->data;
            }
            position++;
            current = current->next;
        }
    }
    return nullptr;
}
const Driver *DriverHashTable::driverAt(int index) const
{
    if (index < 0 || index >= count)
    {
        return nullptr;
    }
    int position = 0;
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        const DriverNode *current = table[i];
        while (current != nullptr)
        {
            if (position == index)
            {
                return &current->data;
            }
            position++;
            current = current->next;
        }
    }
    return nullptr;
}
void DriverHashTable::displayDrivers() const
{
    if (isEmpty())
    {
        cout << "No drivers registered." << endl;
        return;
    }
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        const DriverNode *current = table[i];
        while (current != nullptr)
        {
            cout << "Driver ID: " << current->data.id << endl;
            cout << "Name: " << current->data.name << endl;
            cout << "Location ID: " << current->data.location << endl;
            cout << "Busy Until: " << current->data.busyUntil << endl;
            cout << "Total Trips: " << current->data.history.tripCount() << endl;
            cout << "------------------------" << endl;
            current = current->next;
        }
    }
}
int DriverHashTable::driverCount() const
{
    return count;
}
bool DriverHashTable::isEmpty() const
{
    return count == 0;
}
void DriverHashTable::clear()
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        DriverNode *current = table[i];
        while (current != nullptr)
        {
            DriverNode *temp = current;
            current = current->next;
            delete temp;
        }
        table[i] = nullptr;
    }
    count = 0;
}
bool DriverHashTable::save(ostream &out) const
{
    out << count << '\n';

    for (int i = 0; i < TABLE_SIZE; i++)
    {
        const DriverNode *current = table[i];

        while (current != nullptr)
        {
            const Driver &driver = current->data;

            out << driver.id << ' '
                << driver.location << ' '
                << driver.busyUntil << '\n';

            out << driver.name << '\n';

            if (!out || !driver.history.save(out))
            {
                return false;
            }

            current = current->next;
        }
    }

    return static_cast<bool>(out);
}

bool DriverHashTable::load(istream &in)
{
    int savedCount;

    if (!(in >> savedCount) || savedCount < 0)
    {
        return false;
    }

    DriverHashTable temporary;

    for (int i = 0; i < savedCount; i++)
    {
        int id;
        string name;
        int location;
        int busyUntil;

        if (!(in >> id >> location >> busyUntil))
        {
            return false;
        }

        string remainingLine;
        getline(in, remainingLine);

        if (remainingLine.find_first_not_of(" \t\r") != string::npos)
        {
            return false;
        }

        if (!getline(in, name))
        {
            return false;
        }

        if (!temporary.addDriver(id, name, location))
        {
            return false;
        }

        if (!temporary.updateDriver(id, location, busyUntil))
        {
            return false;
        }

        Driver *driver = temporary.searchDriver(id);

        if (!driver->history.load(in, id))
        {
            return false;
        }
    }

    clear();

    for (int i = 0; i < TABLE_SIZE; i++)
    {
        table[i] = temporary.table[i];
        temporary.table[i] = nullptr;
    }

    count = temporary.count;
    temporary.count = 0;

    return true;
}