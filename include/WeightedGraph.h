#ifndef WEIGHTED_GRAPH_H
#define WEIGHTED_GRAPH_H
#include <string>
struct Location { std::string name; };
struct Edge { int to, weight; Edge* next; };
class WeightedGraph {
    Location* locations;
    Edge** adjacency;
    int count, capacity;
    void clear();
    void dijkstra(int src,int dist[],int parent[]) const;
public:
    static constexpr int INF=1000000000;
    WeightedGraph();
    ~WeightedGraph();
    WeightedGraph(const WeightedGraph&)=delete;
    WeightedGraph& operator=(const WeightedGraph&)=delete;
    int addLocation(const std::string& name);
    bool addRoad(int u,int v,int weight);
    void shortestDistances(int src,int dist[]) const;
    int printShortestPath(int src,int dst) const;
    void displayRoadNetwork() const;
    int locationCount() const { return count; }
    std::string locationName(int id) const;
    bool save(const std::string& path="roads.txt") const;
    bool load(const std::string& path="roads.txt");
};
#endif
