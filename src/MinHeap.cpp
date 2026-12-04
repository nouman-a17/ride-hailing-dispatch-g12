#include "MinHeap.h"
MinHeap::MinHeap(): heap(new HeapEntry[8]), size(0), capacity(8) {}
MinHeap::~MinHeap(){ delete[] heap; }
bool MinHeap::empty() const { return size == 0; }
void MinHeap::push(int vertex,int cost){
    if(size==capacity){
        capacity*=2;
        HeapEntry* next=new HeapEntry[capacity];
        for(int i=0;i<size;i++) next[i]=heap[i];
        delete[] heap; heap=next;
    }
    int i=size++;
    heap[i]={vertex,cost};
    while(i>0){
        int p=(i-1)/2;
        if(heap[p].cost<=heap[i].cost) break;
        HeapEntry t=heap[p]; heap[p]=heap[i]; heap[i]=t; i=p;
    }
}
bool MinHeap::pop(HeapEntry& outEntry){
    if(empty()) return false;
    outEntry=heap[0]; heap[0]=heap[--size];
    int i=0;
    while(2*i+1<size){
        int c=2*i+1;
        if(c+1<size && heap[c+1].cost<heap[c].cost) c++;
        if(heap[i].cost<=heap[c].cost) break;
        HeapEntry t=heap[i]; heap[i]=heap[c]; heap[c]=t; i=c;
    }
    return true;
}
