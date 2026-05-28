#include "../lib_graph/graph_matrix.h"
const double INF = std::numeric_limits<double>::infinity();

GraphMatrix::GraphMatrix(int vertices) {
    _data.resize(vertices, std::vector<double>(vertices, INF));

    for (int i = 0; i < vertices; i++)
        _data[i][i] = 0.0;
}

void GraphMatrix::addEdge(int i, int j, double weight) {
    if (weight < 0)
        throw std::logic_error("weight > 0");

    if (i >= _data.size() || j >= _data.size())
        throw std::out_of_range("Vertex index out of range");
    if (i == j) return;
    _data[i][j] = weight;
    _data[j][i] = weight;
}

int GraphMatrix::getVertexCount() const{
    return _data.size();
}

std::vector<std::pair<int, double>> GraphMatrix::getNeighbors(int i) const {
    if (i >= _data.size())
        throw std::out_of_range("Vertex index out of range");
    
    std::vector<std::pair<int, double>> neighbors;
    for (int j = 0; j < _data.size(); j++) {
        if (_data[i][j] != 0.0 && _data[i][j] != INF)
            neighbors.push_back({ j, _data[i][j] });
        
    }
    return neighbors;
}