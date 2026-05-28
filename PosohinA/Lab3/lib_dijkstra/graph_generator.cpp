#include "../lib_dijkstra/graph_generator.h"
#include "../lib_graph/graph_list.h"
#include <vector>
#include <ctime>

void shuffleVector(std::vector<int>& vec) {
    for (int i = vec.size() - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        std::swap(vec[i], vec[j]);
    }
}

double randomWeight(double minWeight, double maxWeight) {
    double range = maxWeight - minWeight;
    double random = (double)rand() / RAND_MAX;
    return minWeight + random * range;
}

std::unique_ptr<Graph> GraphGenerator::generateConnected(int vertices,double density,double minWeight,double maxWeight,unsigned seed) {

    if (vertices < 0) 
        throw std::invalid_argument("Number of vertices must be non-negative");

    if (density < 0.0 || density > 1.0) 
        throw std::invalid_argument("Density must be between 0.0 and 1.0");
    
    if (minWeight > maxWeight) 
        throw std::invalid_argument("minWeight must be <= maxWeight");
    
    if (minWeight < 0) 
        throw std::invalid_argument("Weights must be non-negative");
    

    if (seed == 0)
        srand((unsigned)time(nullptr));

    else 
        srand(seed);

    auto graph = std::make_unique<GraphList>(vertices);

    if (vertices <= 1) return graph;

    std::vector<int> connected;
    std::vector<int> unconnected;

    connected.push_back(0);
    for (int i = 1; i < vertices; i++) 
        unconnected.push_back(i);
    

    shuffleVector(unconnected);

    for (int v : unconnected) {
        int randomIdx = rand() % connected.size();
        int u = connected[randomIdx];
        double weight = randomWeight(minWeight, maxWeight);
        graph->addEdge(u, v, weight);
        connected.push_back(v);
    }

    fillEdges(*graph, density, minWeight, maxWeight);

    return graph;
}

std::unique_ptr<Graph> GraphGenerator::generate(
    int vertices,
    double density,
    double minWeight,
    double maxWeight,
    unsigned seed) {

    if (vertices < 0) {
        throw std::invalid_argument("Number of vertices must be non-negative");
    }
    if (density < 0.0 || density > 1.0) {
        throw std::invalid_argument("Density must be between 0.0 and 1.0");
    }
    if (minWeight > maxWeight) {
        throw std::invalid_argument("minWeight must be <= maxWeight");
    }
    if (minWeight < 0) {
        throw std::invalid_argument("Weights must be non-negative");
    }

    if (seed == 0) {
        srand((unsigned)time(nullptr));
    }
    else {
        srand(seed);
    }

    auto graph = std::make_unique<GraphList>(vertices);

    if (vertices <= 1) return graph;

    fillEdges(*graph, density, minWeight, maxWeight);

    return graph;
}

void GraphGenerator::fillEdges(Graph& graph, double density,
    double minWeight, double maxWeight) {
    int V = graph.getVertexCount();
    if (V <= 1) return;

    int maxEdges = V * (V - 1) / 2;
    int targetEdges = (int)(density * maxEdges);

    int existingEdges = 0;
    for (int i = 0; i < V; i++) {
        existingEdges += graph.getNeighbors(i).size();
    }
    existingEdges /= 2;

    if (existingEdges >= targetEdges) return;

    std::vector<std::pair<int, int>> missingEdges;
    for (int i = 0; i < V; i++) {
        for (int j = i + 1; j < V; j++) {
            bool edgeExists = false;
            for (auto& neighbor : graph.getNeighbors(i)) {
                if (neighbor.first == j) {
                    edgeExists = true;
                    break;
                }
            }
            if (!edgeExists) {
                missingEdges.push_back({ i, j });
            }
        }
    }

    for (int i = missingEdges.size() - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        std::swap(missingEdges[i], missingEdges[j]);
    }

    int edgesToAdd = targetEdges - existingEdges;
    for (int i = 0; i < edgesToAdd && i < missingEdges.size(); i++) {
        int u = missingEdges[i].first;
        int v = missingEdges[i].second;
        double weight = randomWeight(minWeight, maxWeight);
        graph.addEdge(u, v, weight);
    }
}