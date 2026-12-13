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