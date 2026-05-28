#ifndef LIB_DIJIKSTRA_GRAPGH_GENERATOR_H
#define LIB_DIJIKSTRA_GRAPGH_GENERATOR_H

#include "../lib_graph/graph.h"
#include <random>

class GraphGenerator {
static void fillEdges(Graph&, double, double, double);

public:
    static std::unique_ptr<Graph> generateConnected(int,double,double minWeight = 1.0,double maxWeight = 10.0,unsigned seed = 0);
    static std::unique_ptr<Graph> generate(int,double,double minWeight = 1.0,double maxWeight = 10.0,unsigned seed = 0);
};

#endif // !LIB_DIJIKSTRA_GRAPGH_GENERATOR_H
