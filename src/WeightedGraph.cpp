#include "WeightedGraph.h"
#include "MinHeap.h"
#include <iostream>
#include <fstream>
WeightedGraph::WeightedGraph(): locations(new Location[8]), adjacency(new Edge*[8]()), count(0),capacity(8){}
void WeightedGraph::clear(){
    for(int i=0;i<count;i++) while(adjacency[i]){ Edge* e=adjacency[i]; adjacency[i]=e->next; delete e; }
    count=0;
}
WeightedGraph::~WeightedGraph(){ clear(); delete[] locations; delete[] adjacency; }
int WeightedGraph::addLocation(const std::string& name)
{
    // Reject empty names and names containing new lines
    if (name.find_first_not_of(" \t\r\n") == std::string::npos ||
        name.find_first_of("\r\n") != std::string::npos)
        return -1;
    // Remove spaces from the beginning and end
    std::string cleanName = name.substr(
        name.find_first_not_of(" \t"),
        name.find_last_not_of(" \t") -
        name.find_first_not_of(" \t") + 1
    );
    // Convert name to lowercase for comparison
    std::string lowerName = cleanName;
    for (std::string::size_type i = 0; i < lowerName.length(); i++)
    {
        if (lowerName[i] >= 'A' && lowerName[i] <= 'Z')
            lowerName[i] += 'a' - 'A';
    }
    // Check for duplicate locations
    for (int i = 0; i < count; i++)
    {
        std::string existingName = locations[i].name;
        for (std::string::size_type j = 0; j < existingName.length(); j++)
        {
            if (existingName[j] >= 'A' && existingName[j] <= 'Z')
                existingName[j] += 'a' - 'A';
        }
        if (existingName == lowerName)
            return -1;
    }
    // Increase capacity when the array is full
    if (count == capacity)
    {
        capacity *= 2;
        Location* l = new Location[capacity];
        Edge** a = new Edge*[capacity]();
        for (int i = 0; i < count; i++)
        {
            l[i] = locations[i];
            a[i] = adjacency[i];
        }
        delete[] locations;
        delete[] adjacency;
        locations = l;
        adjacency = a;
    }
    locations[count].name = cleanName;
    adjacency[count] = nullptr;
    return count++;
}
bool WeightedGraph::addRoad(int u,int v,int weight){
    if(u<0||v<0||u>=count||v>=count||u==v||weight<=0||weight>=INF) return false;
    for(Edge* e=adjacency[u];e;e=e->next) if(e->to==v) return false;
    adjacency[u]=new Edge{v,weight,adjacency[u]}; adjacency[v]=new Edge{u,weight,adjacency[v]}; return true;
}
std::string WeightedGraph::locationName(int id) const {return id>=0&&id<count?locations[id].name:"";}
void WeightedGraph::dijkstra(int src,int dist[],int parent[]) const {
    for(int i=0;i<count;i++){dist[i]=INF;if(parent) parent[i]=-1;}
    if(src<0||src>=count) return;
    MinHeap heap; dist[src]=0; heap.push(src,0); HeapEntry entry;
    while(heap.pop(entry)){
        int u=entry.vertex;
        if(entry.cost!=dist[u]) continue;
        for(Edge* e=adjacency[u];e;e=e->next){
            if(dist[u]<=INF-e->weight && dist[u]+e->weight<dist[e->to]){
                dist[e->to]=dist[u]+e->weight;
                if(parent) parent[e->to]=u;
                heap.push(e->to,dist[e->to]);
            }
        }
    }
}
void WeightedGraph::shortestDistances(int src,int dist[]) const {dijkstra(src,dist,nullptr);}
int WeightedGraph::printShortestPath(int src,int dst) const {
    if(src<0||dst<0||src>=count||dst>=count) return -1;
    int* dist=new int[count]; int* parent=new int[count]; dijkstra(src,dist,parent);
    int result=dist[dst];
    if(result==INF) std::cout<<"No route\n";
    else {int* path=new int[count]; int n=0; for(int v=dst;v!=-1;v=parent[v]) path[n++]=v;
        for(int i=n-1;i>=0;i--) std::cout<<locations[path[i]].name<<(i?" -> ":"\n");
        std::cout<<"Distance: "<<result<<'\n'; delete[] path;}
    delete[] dist; delete[] parent; return result==INF?-1:result;
}
bool WeightedGraph::save(const std::string& path) const {
    std::ofstream f(path); if(!f) return false;
    f<<count<<'\n'; for(int i=0;i<count;i++) f<<locations[i].name<<'\n';
    int roads=0; for(int i=0;i<count;i++) for(Edge* e=adjacency[i];e;e=e->next) if(i<e->to) roads++;
    f<<roads<<'\n'; for(int i=0;i<count;i++) for(Edge* e=adjacency[i];e;e=e->next) if(i<e->to) f<<i<<' '<<e->to<<' '<<e->weight<<'\n';
    return bool(f);
}
bool WeightedGraph::load(const std::string& path){
    std::ifstream f(path); int n,m; std::string name;
    if(!(f>>n)||n<0||n>100000) return false;
    std::getline(f,name); WeightedGraph temp;
    for(int i=0;i<n;i++) if(!std::getline(f,name)||temp.addLocation(name)<0) return false;
    if(!(f>>m)||m<0) return false;
    for(int i=0;i<m;i++){int u,v,w;if(!(f>>u>>v>>w)||!temp.addRoad(u,v,w)) return false;}
    std::string extra; if(f>>extra) return false;
    Location* l=locations;locations=temp.locations;temp.locations=l;
    Edge** a=adjacency;adjacency=temp.adjacency;temp.adjacency=a;
    int t=count;count=temp.count;temp.count=t;t=capacity;capacity=temp.capacity;temp.capacity=t;
    return true;
}
// Display all locations and their connected roads
void WeightedGraph::displayRoadNetwork() const
{
    if (count == 0)
    {
        std::cout << "No locations available.\n";
        return;
    }
    std::cout << "\n--- COMPLETE ROAD NETWORK ---\n";
    for (int i = 0; i < count; i++)
    {
        std::cout << "\n" << locations[i].name << ":\n";
        const Edge* current = adjacency[i];
        if (current == nullptr)
        {
            std::cout << "  No connected roads.\n";
        }
        while (current != nullptr)
        {
            std::cout << "  -> "
                      << locations[current->to].name
                      << " (" << current->weight
                      << " minutes)\n";
            current = current->next;
        }
    }
}
