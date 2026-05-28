#ifndef LIB_INTERFASE_INTERFASE_H
#define LIB_INTERFASE_INTERFASE_H
#include "../lib_graph/graph.h"
#include "../lib_dijkstra/dijkstra.h"

class Application {
private:
    std::unique_ptr<Graph> graph;
    DijkstraResult result;
    bool dijkstraRun;
    int heapType;
    int dValue;

    void createGraph();
    void createGraphManually();
    void createGraphRandom();
    void chooseHeap();
    void runDijkstra1();
    void showResults();
    void printGraph() const;
    void printPath(int target) const;
    void printAllDistances() const;

public:
    Application();
    void run();
};
#endif // !LIB_INTERFASE_INTERFASE_H
