#ifndef LIB_DIJIKSTRA_DIJIKSTRA_H
#define LIB_DIJIKSTRA_DIJIKSTRA_H
#include "../lib_graph/graph.h"
#include "../lib_heap/priority_queue.h"
#include <vector>
#include <memory>


struct DijkstraResult {
    std::vector<double> distance;
    std::vector<int> parent;
    int startVertex; 
    int vertexCount;
};


DijkstraResult runDijkstra(const Graph& graph, int start,
    std::unique_ptr<PriorityQueue> queue);


std::vector<int> getPath(const DijkstraResult& result, int target);

double getDistance(const DijkstraResult& result, int target);


bool isReachable(const DijkstraResult& result, int target);

#endif // !LIB_DIJIKSTRA_DIJIKSTRA_H
