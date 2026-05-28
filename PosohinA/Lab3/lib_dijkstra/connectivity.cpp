#include "../lib_dijkstra/connectivity.h"
#include <queue>

bool isConnected(const Graph& graph, int start) {
    return findUnreachableVertices(graph, start).empty();
}

std::vector<int> findUnreachableVertices(const Graph& graph, int start) {
    int V = graph.getVertexCount();
    std::vector<bool> visited(V, false);
    std::queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        for (auto& neighbor : graph.getNeighbors(v)) {
            int u = neighbor.first;
            if (!visited[u]) {
                visited[u] = true;
                q.push(u);
            }
        }
    }

    std::vector<int> unreachable;
    for (int i = 0; i < V; i++) {
        if (!visited[i])
            unreachable.push_back(i);
        
    }
    return unreachable;
}