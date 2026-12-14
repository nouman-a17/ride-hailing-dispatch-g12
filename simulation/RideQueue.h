#ifndef RIDE_QUEUE_H
#define RIDE_QUEUE_H

#include <iostream>
#include <string>

struct RideRequest {
    int id;
    std::string rider;
    int pickup;
    int drop;
    int requestedAt;
};

class RideQueue {
public:
    RideQueue() = default;
    ~RideQueue();
    RideQueue(const RideQueue&) = delete;
    RideQueue& operator=(const RideQueue&) = delete;

    void enqueue(const RideRequest& request);
    bool peek(RideRequest& request) const;
    bool dequeue(RideRequest& request);
    int size() const { return count; }
    int countInZone(int zone) const;
    bool save(std::ostream& out) const;
    bool load(std::istream& in);

private:
    friend class DispatchSystem;
    void popFront();
    void swap(RideQueue& other);

    struct RideNode {
        RideRequest data;
        RideNode* next;
    };

    RideNode* front = nullptr;
    RideNode* rear = nullptr;
    int count = 0;
};

#endif
