#include "RideQueue.h"
#include <iostream>
#include <string>
RideQueue::~RideQueue()
{
    while (front != nullptr)
    {
        RideNode *next = front->next;
        delete front;
        front = next;
    }
}
void RideQueue::enqueue(const RideRequest &request)
{
    RideNode *node = new RideNode{request, nullptr};
    if (rear == nullptr)
    {
        front = node;
    }
    else
    {
        rear->next = node;
    }
    rear = node;
    ++count;
}
bool RideQueue::peek(RideRequest &request) const
{
    if (front == nullptr)
    {
        return false;
    }
    request = front->data;
    return true;
}
bool RideQueue::dequeue(RideRequest &request)
{
    if (!peek(request))
    {
        return false;
    }
    popFront();
    return true;
}
void RideQueue::popFront()
{
    RideNode *node = front;
    front = front->next;
    if (front == nullptr)
    {
        rear = nullptr;
    }
    delete node;
    --count;
}
int RideQueue::countInZone(int zone) const
{
    int inZone = 0;
    for (const RideNode *node = front; node != nullptr; node = node->next)
    {
        if (node->data.pickup == zone)
        {
            ++inZone;
        }
    }
    return inZone;
}
bool RideQueue::save(std::ostream &out) const
{
    for (const RideNode *node = front; node != nullptr; node = node->next)
    {
        const RideRequest &request = node->data;
        out << request.id << ' ' << request.pickup << ' ' << request.drop << ' '
            << request.requestedAt << ' ';
        out << '"';
        for (char ch : request.rider)
        {
            if (ch == '"' || ch == '\\')
            {
                out << '\\';
            }
            out << ch;
        }
        out << '"' << '\n';
    }
    return static_cast<bool>(out);
}
bool RideQueue::load(std::istream &in)
{
    RideQueue loaded;
    std::string line;
    while (std::getline(in, line))
    {
        std::string::size_type pos = 0;
        // Skip leading whitespace
        while (pos < line.length() && (line[pos] == ' ' || line[pos] == '\t' || line[pos] == '\r'))
        {
            ++pos;
        }
        if (pos == line.length())
        {
            continue;
        }
        int values[4];
        // Read four integer fields
        for (int i = 0; i < 4; i++)
        {
            while (pos < line.length() && (line[pos] == ' ' || line[pos] == '\t'))
            {
                ++pos;
            }
            if (pos == line.length() || line[pos] < '0' || line[pos] > '9')
            {
                return false;
            }
            int value = 0;
            while (pos < line.length() && line[pos] >= '0' && line[pos] <= '9')
            {
                int digit = line[pos] - '0';
                // Prevent integer overflow
                if (value > (2147483647 - digit) / 10)
                {
                    return false;
                }
                value = value * 10 + digit;
                ++pos;
            }
            values[i] = value;
            // Require a separator after each number
            if (pos == line.length() || (line[pos] != ' ' && line[pos] != '\t'))
            {
                return false;
            }
        }
        RideRequest request{};
        request.id = values[0];
        request.pickup = values[1];
        request.drop = values[2];
        request.requestedAt = values[3];
        while (pos < line.length() && (line[pos] == ' ' || line[pos] == '\t'))
        {
            ++pos;
        }
        // Check opening quotation mark
        if (pos == line.length() || line[pos] != '"')
        {
            return false;
        }
        ++pos;
        bool closed = false;
        // Read rider name
        while (pos < line.length())
        {
            char ch = line[pos++];
            if (ch == '"')
            {
                closed = true;
                break;
            }
            if (ch == '\\')
            {
                if (pos == line.length())
                {
                    return false;
                }
                ch = line[pos++];
            }
            if (ch == '\r')
            {
                return false;
            }
            request.rider += ch;
        }
        // Validate request
        if (!closed || request.id <= 0 || request.rider.empty())
        {
            return false;
        }
        // Reject unexpected trailing characters
        while (pos < line.length() && (line[pos] == ' ' || line[pos] == '\t' || line[pos] == '\r'))
        {
            ++pos;
        }
        if (pos != line.length())
        {
            return false;
        }
        loaded.enqueue(request);
    }
    if (in.bad() || !in.eof())
    {
        return false;
    }
    swap(loaded);
    return true;
}
void RideQueue::swap(RideQueue &other)
{
    RideNode *tempFront = front;
    front = other.front;
    other.front = tempFront;
    RideNode *tempRear = rear;
    rear = other.rear;
    other.rear = tempRear;
    int tempCount = count;
    count = other.count;
    other.count = tempCount;
}
