#include "RideQueue.h"

#include <iomanip>
#include <istream>
#include <ostream>
#include <sstream>
#include <utility>

RideQueue::~RideQueue() {
    while (front != nullptr) {
        RideNode* next = front->next;
        delete front;
        front = next;
    }
}

void RideQueue::enqueue(const RideRequest& request) {
    RideNode* node = new RideNode{request, nullptr};
    if (rear == nullptr) {
        front = node;
    } else {
        rear->next = node;
    }
    rear = node;
    ++count;
}

bool RideQueue::peek(RideRequest& request) const {
    if (front == nullptr) {
        return false;
    }
    request = front->data;
    return true;
}

bool RideQueue::dequeue(RideRequest& request) {
    if (!peek(request)) {
        return false;
    }
    popFront();
    return true;
}

void RideQueue::popFront() {
    RideNode* node = front;
    front = front->next;
    if (front == nullptr) {
        rear = nullptr;
    }
    delete node;
    --count;
}

int RideQueue::countInZone(int zone) const {
    int inZone = 0;
    for (const RideNode* node = front; node != nullptr; node = node->next) {
        if (node->data.pickup == zone) {
            ++inZone;
        }
    }
    return inZone;
}

bool RideQueue::save(std::ostream& out) const {
    for (const RideNode* node = front; node != nullptr; node = node->next) {
        const RideRequest& request = node->data;
        out << request.id << ' ' << request.pickup << ' ' << request.drop
            << ' ' << request.requestedAt << ' ' << std::quoted(request.rider) << '\n';
    }
    return static_cast<bool>(out);
}

bool RideQueue::load(std::istream& in) {
    RideQueue loaded;
    std::string line;
    while (std::getline(in, line)) {
        std::istringstream record(line);
        record >> std::ws;
        if (record.eof()) {
            continue;
        }

        RideRequest request{};
        if (!(record >> request.id >> request.pickup >> request.drop >> request.requestedAt
              >> std::quoted(request.rider)) || request.id <= 0 || request.pickup < 0
            || request.drop < 0 || request.requestedAt < 0 || request.rider.empty()) {
            return false;
        }
        record >> std::ws;
        if (!record.eof()) {
            return false;
        }
        loaded.enqueue(request);
    }
    if (in.bad() || !in.eof()) {
        return false;
    }

    swap(loaded);
    return true;
}

void RideQueue::swap(RideQueue& other) {
    std::swap(front, other.front);
    std::swap(rear, other.rear);
    std::swap(count, other.count);
}
