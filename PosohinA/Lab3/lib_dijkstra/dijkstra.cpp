#include "dijkstra.h"
#include <stdexcept>

DijkstraResult runDijkstra(const Graph& graph, int start,
    std::unique_ptr<PriorityQueue> queue) {
    int V = graph.getVertexCount();
    const double INF = std::numeric_limits<double>::infinity();

    if (start < 0 || start >= V) 
        throw std::out_of_range("Start vertex out of range");
    

    std::vector<double> dist(V, INF);
    std::vector<int> parent(V, -1);

    dist[start] = 0;
    queue->insert(start, 0);

    while (!queue->isEmpty()) {
        std::pair<int, double> minPair = queue->extractMin();
        int u = minPair.first;
        double d = minPair.second;

        if (d > dist[u]) continue;

        for (auto& neighbor : graph.getNeighbors(u)) {
            int v = neighbor.first;
            double weight = neighbor.second;
            double newDist = dist[u] + weight;

            if (newDist < dist[v]) {
                dist[v] = newDist;
                parent[v] = u;
                queue->insert(v, newDist);
            }
        }
    }

    return { dist, parent, start, V };
}

std::vector<int> getPath(const DijkstraResult& result, int target) {
    if (target < 0 || target >= result.vertexCount) 
        throw std::out_of_range("Target vertex out of range");
    

    const double INF = std::numeric_limits<double>::infinity();
    if (result.distance[target] == INF)
        return {}; 

    std::vector<int> path;
    int current = target;

    while (current != -1) {
        path.push_back(current);
        current = result.parent[current];
    }

    std::reverse(path.begin(), path.end());

    return path;
}

double getDistance(const DijkstraResult& result, int target) {
    if (target < 0 || target >= result.vertexCount) 
        throw std::out_of_range("Target vertex out of range");

    return result.distance[target];
}

bool isReachable(const DijkstraResult& result, int target) {
    if (target < 0 || target >= result.vertexCount) 
        return false;

    const double INF = std::numeric_limits<double>::infinity();
    return result.distance[target] != INF;
}