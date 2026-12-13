#include "TripList.h"
#include <iostream>
#include <cmath>
using namespace std;
TripList::TripList()
{
    head = nullptr;
    tail = nullptr;
    count = 0;
}
TripList::~TripList()
{
    clear();
}
bool TripList::addTrip(const Trip &trip)
{
    if (trip.driverId < 0 || trip.requestId <= 0 || !isfinite(trip.fare) || trip.fare < 0 ||
        trip.wait < 0)
    {
        return false;
    }
    TripNode *newNode = new TripNode;
    newNode->data = trip;
    newNode->next = nullptr;
    if (head == nullptr)
    {
        head = newNode;
        tail = newNode;
    }
    else
    {
        tail->next = newNode;
        tail = newNode;
    }
    count++;
    return true;
}
void TripList::displayTrips() const
{
    if (isEmpty())
    {
        cout << "No trip history available." << endl;
        return;
    }
    TripNode *current = head;
    while (current != nullptr)
    {
        cout << "Driver ID: " << current->data.driverId << endl;
        cout << "Request ID: " << current->data.requestId << endl;
        cout << "Fare: " << current->data.fare << endl;
        cout << "Waiting Time: " << current->data.wait << " minutes" << endl;
        cout << "------------------------" << endl;
        current = current->next;
    }
}
int TripList::tripCount() const
{
    return count;
}
double TripList::totalFare() const
{
    double total = 0;
    TripNode *current = head;
    while (current != nullptr)
    {
        total += current->data.fare;
        current = current->next;
    }
    return total;
}
double TripList::averageWait() const
{
    if (isEmpty())
    {
        return 0;
    }
    double totalWait = 0;
    TripNode *current = head;
    while (current != nullptr)
    {
        totalWait += current->data.wait;
        current = current->next;
    }
    return totalWait / count;
}
bool TripList::isEmpty() const
{
    return head == nullptr;
}
void TripList::clear()
{
    while (head != nullptr)
    {
        TripNode *temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
    count = 0;
}