#ifndef GRAPH_GRAPH_MATRIX_H
#define GRAPH_GRAPH_MATRIX_H
#include "../lib_graph/graph.h"

class GraphMatrix : public Graph {
private:
    std::vector<std::vector<double>> _data;
public:
    explicit GraphMatrix(int);
    void addEdge(int, int, double) override;
    int getVertexCount() const override;
    std::vector<std::pair<int, double>> getNeighbors(int) const override;
};
#endif // GRAPH_GRAPH_LIST_H
