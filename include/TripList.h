#ifndef TRIP_LIST_H
#define TRIP_LIST_H
#include <fstream>
struct Trip
{
    int driverId;
    int requestId;
    double fare;
    int wait;
};
class TripList
{
  private:
    struct TripNode
    {
        Trip data;
        TripNode *next;
    };
    TripNode *head;
    TripNode *tail;
    int count;

  public:
    TripList();
    ~TripList();
    TripList(const TripList &) = delete;
    TripList &operator=(const TripList &) = delete;
    bool addTrip(const Trip &trip);
    void displayTrips() const;
    int tripCount() const;
    double totalFare() const;
    double averageWait() const;
    bool isEmpty() const;
    bool save(std::ostream &out) const;
    bool load(std::istream &in, int driverId);
    void clear();
};
#endif