#ifndef LIB_DIJIKSTRA_CONNECTIVITY_H
#define LIB_DIJIKSTRA_CONNECTIVITY_H

#include "../lib_dijkstra/graph_generator.h"
#include <vector>

bool isConnected(const Graph& graph, int start);

std::vector<int> findUnreachableVertices(const Graph& graph, int start);

#endif // !LIB_DIJIKSTRA_CONNECTIVITY_H