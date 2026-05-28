#include <gtest/gtest.h>
#include "graph_matrix.h"

TEST(AdjacencyMatrixTest, CreateGraph) {
    GraphMatrix g(4);
    EXPECT_EQ(g.getVertexCount(), 4);
}

TEST(AdjacencyMatrixTest, AddEdge) {
    GraphMatrix g(3);
    g.addEdge(0, 1, 2.5);

    auto neighbors = g.getNeighbors(0);
    EXPECT_EQ(neighbors.size(), 1);
    EXPECT_EQ(neighbors[0].first, 1);
    EXPECT_EQ(neighbors[0].second, 2.5);
}

TEST(AdjacencyMatrixTest, UndirectedEdge) {
    GraphMatrix g(3);
    g.addEdge(2, 1, 2.5);

    auto neighbors1 = g.getNeighbors(1);
    EXPECT_EQ(neighbors1.size(), 1);
    EXPECT_EQ(neighbors1[0].first, 2);
    EXPECT_EQ(neighbors1[0].second, 2.5);

    auto neighbors2 = g.getNeighbors(2);
    EXPECT_EQ(neighbors2.size(), 1);
    EXPECT_EQ(neighbors2[0].first, 1);
    EXPECT_EQ(neighbors2[0].second, 2.5);
}

TEST(AdjacencyMatrixTest, NoEdge) {
    GraphMatrix g(3);
    g.addEdge(0, 1, 2.5);

    auto neighbors = g.getNeighbors(2);
    EXPECT_EQ(neighbors.size(), 0);
}

TEST(GraphMatrixTest, OverwriteEdge) {
    GraphMatrix g(2);
    g.addEdge(0, 1, 5.0);
    g.addEdge(0, 1, 10.0);  

    auto neighbors = g.getNeighbors(0);
    EXPECT_EQ(neighbors.size(), 1);                  
    EXPECT_EQ(neighbors[0].second, 10.0); 

    auto neighbors2 = g.getNeighbors(1);
    EXPECT_EQ(neighbors2.size(), 1);
    EXPECT_EQ(neighbors2[0].second, 10.0);  
}

TEST(GraphMatrixTest, MultipleEdges) {
    GraphMatrix g(4);
    g.addEdge(0, 1, 2.0);
    g.addEdge(0, 2, 3.0);
    g.addEdge(0, 3, 4.0);

    auto neighbors = g.getNeighbors(0);
    EXPECT_EQ(neighbors.size(), 3);
}

TEST(GraphMatrixTest, NegativeWeightThrows) {
    GraphMatrix g(3);
    EXPECT_ANY_THROW(g.addEdge(0, 1, -5.0));
    EXPECT_ANY_THROW(g.addEdge(0, 1, -0.1));
}

TEST(GraphMatrixTest, ZeroWeightOk) {
    GraphMatrix g(3);
    EXPECT_NO_THROW(g.addEdge(0, 1, 0.0));
}