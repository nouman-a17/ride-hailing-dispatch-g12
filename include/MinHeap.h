#ifndef MIN_HEAP_H
#define MIN_HEAP_H
struct HeapEntry { int vertex, cost; };
class MinHeap {
    HeapEntry* heap;
    int size, capacity;
public:
    MinHeap();
    ~MinHeap();
    MinHeap(const MinHeap&) = delete;
    MinHeap& operator=(const MinHeap&) = delete;
    void push(int vertex, int cost);
    bool pop(HeapEntry& outEntry);
    bool empty() const;
};
#endif
