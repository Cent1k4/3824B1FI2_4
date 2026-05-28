#ifndef LIB_GRAPH_GRAPH_H
#define LIB_GRAPH_GRAPH_H
#include <vector>
#include <stdexcept>

class Graph {
public:
    virtual ~Graph() = default;
    virtual void addEdge(int, int, double) = 0;
    virtual int getVertexCount() const = 0;
    virtual std::vector<std::pair<int, double>> getNeighbors(int) const = 0;
};

#endif // !LIB_GRAPH_GRAPH_H
