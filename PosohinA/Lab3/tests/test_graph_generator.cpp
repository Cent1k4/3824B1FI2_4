#include <gtest/gtest.h>
#include "../lib_dijkstra/graph_generator.h"
#include "connectivity.h"

TEST(GraphGeneratorTest, GenerateConnectedIsConnected) {
    auto graph = GraphGenerator::generateConnected(10, 0.5, 1.0, 10.0, 42);
    EXPECT_EQ(graph->getVertexCount(), 10);

    auto unreachable = findUnreachableVertices(*graph, 0);
    EXPECT_TRUE(unreachable.empty()); 
}

TEST(GraphGeneratorTest, DensityZeroTree) {
    auto graph = GraphGenerator::generateConnected(7, 0.0, 1.0, 5.0, 123);

    int edgeCount = 0;
    for (int i = 0; i < graph->getVertexCount(); i++) {
        edgeCount += graph->getNeighbors(i).size();
    }
    edgeCount /= 2;

    EXPECT_EQ(edgeCount, 6); 
}

TEST(GraphGeneratorTest, CompleteGraph) {
    int V = 6;
    auto graph = GraphGenerator::generateConnected(V, 1.0, 1.0, 1.0, 456);

    for (int i = 0; i < V; i++)
        EXPECT_EQ(graph->getNeighbors(i).size(), V - 1); 
    
}

TEST(GraphGeneratorTest, ZeroVertices) {
    auto graph = GraphGenerator::generateConnected(0, 0.5, 1.0, 10.0, 42);
    EXPECT_EQ(graph->getVertexCount(), 0);
}

TEST(GraphGeneratorTest, OneVertex) {
    auto graph = GraphGenerator::generateConnected(1, 0.5, 1.0, 10.0, 42);
    EXPECT_EQ(graph->getVertexCount(), 1);
    EXPECT_TRUE(graph->getNeighbors(0).empty());
}


TEST(GraphGeneratorTest, NegativeVertices) {
    EXPECT_ANY_THROW(GraphGenerator::generateConnected(-1, 0.5, 1.0, 10.0, 42));
}

TEST(GraphGeneratorTest, InvalidDensity) {
    EXPECT_ANY_THROW(GraphGenerator::generateConnected(10, -0.1, 1.0, 10.0, 42));
    EXPECT_ANY_THROW(GraphGenerator::generateConnected(10, 1.5, 1.0, 10.0, 42));
}

TEST(GraphGeneratorTest, NegativeWeight) {
    EXPECT_ANY_THROW(GraphGenerator::generateConnected(10, 0.5, -1.0, 10.0, 42));
}

TEST(GraphGeneratorTest, MinGreaterThanMax) {
    EXPECT_ANY_THROW(GraphGenerator::generateConnected(10, 0.5, 10.0, 1.0, 42));
}

TEST(GraphGeneratorTest, SameSeedProducesSameGraph) {
    auto g1 = GraphGenerator::generateConnected(10, 0.5, 1.0, 10.0, 999);
    auto g2 = GraphGenerator::generateConnected(10, 0.5, 1.0, 10.0, 999);

    int edges1 = 0, edges2 = 0;
    for (int i = 0; i < 10; i++) {
        edges1 += g1->getNeighbors(i).size();
        edges2 += g2->getNeighbors(i).size();
    }
    EXPECT_EQ(edges1, edges2);
}