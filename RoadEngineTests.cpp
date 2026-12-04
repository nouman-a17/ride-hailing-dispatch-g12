#include <iostream>
#include "WeightedGraph.h"
#include "MinHeap.h"
using namespace std;
int main(){
    cout << "Name: M. Nouman Ashraf" << endl;
    cout << "Roll no: 2502124" << endl;
    cout << endl;
    WeightedGraph g;
    g.addLocation("F-8");g.addLocation("F-10");g.addLocation("G-9");g.addLocation("I-8");
    g.addRoad(0,1,12);g.addRoad(0,2,4);g.addRoad(2,3,3);g.addRoad(1,3,9);
    int failures=0;
    if(g.printShortestPath(0,3)!=7) failures++;
    if(g.addRoad(0,1,12)||g.addRoad(0,3,-1)||g.addLocation("F-8")!=-1) failures++;
    g.addLocation("Disconnected"); if(g.printShortestPath(0,4)!=-1) failures++;
    if(!g.save("roads.txt")) failures++;
    WeightedGraph restored; if(!restored.load("roads.txt")||restored.printShortestPath(0,3)!=7) failures++;
    MinHeap h; for(int i=1000;i>=1;i--) h.push(i,i); HeapEntry e;
    for(int i=1;i<=1000;i++) if(!h.pop(e)||e.cost!=i) failures++;
    if(h.pop(e)) failures++;
    cout<<"Test failures: "<<failures<<endl; return failures?1:0;
}
