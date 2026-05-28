#include "../lib_graph/graph_list.h"

GraphList::GraphList(int vertices) {
    _data.resize(vertices);
}

void GraphList::addEdge(int i, int j, double weight) {
    if (weight < 0)
        throw std::logic_error("weight > 0");
    
    if (i >= _data.size() || j >= _data.size()) 
        throw std::out_of_range("Vertex index out of range");

    if (i == j) return;

    for (auto& pair : _data[i]) {
        if (pair.first == j) {
            pair.second = weight;

            for (auto& pair2 : _data[j]) {
                if (pair2.first == i) {
                    pair2.second = weight;
                    return;
                }
            }
            return;
        }
    }
    _data[j].push_back({ i, weight });
    _data[i].push_back({ j, weight });
}

int GraphList::getVertexCount() const {
    return _data.size();
}

std::vector<std::pair<int, double>> GraphList::getNeighbors(int i) const {
    if (i >= _data.size()) 
        throw std::out_of_range("Vertex index out of range");
    
    return _data[i];
}