#ifndef GRAPH_GRAPH_LIST_H
#define GRAPH_GRAPH_LIST_H
#include "../lib_graph/graph.h"

class GraphList : public Graph {
private:
    std::vector<std::vector<std::pair<int, double>>> _data;
public:
    explicit GraphList(int);
    void addEdge(int, int, double) override;
    int getVertexCount() const override;
    std::vector<std::pair<int, double>> getNeighbors(int) const override;
};

#endif // GRAPH_GRAPH_LIST_H
