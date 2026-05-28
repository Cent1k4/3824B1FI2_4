#include<gtest/gtest.h>
#include"../lib_graph/graph_list.h"

TEST(AdjacencyListTest, CreateGraph) {
    GraphList g(4);
    EXPECT_EQ(g.getVertexCount(), 4);
}

TEST(AdjacencyListTest, AddEdge) {
    GraphList g(3);
    g.addEdge(0, 1, 2.5);

    std::vector<std::pair<int, double>> neighbors = g.getNeighbors(0);
    EXPECT_EQ(neighbors.size(), 1);
    EXPECT_EQ(neighbors[0].first, 1);
    EXPECT_EQ(neighbors[0].second, 2.5);
}

TEST(AdjacencyListTest, UndirectedEdge) {
    GraphList g(3);
    g.addEdge(2, 1, 2.5);

    std::vector<std::pair<int, double>> neighbors = g.getNeighbors(1);
    EXPECT_EQ(neighbors.size(), 1);
    EXPECT_EQ(neighbors[0].first, 2);

    neighbors = g.getNeighbors(2);
    EXPECT_EQ(neighbors[0].first, 1);
    EXPECT_EQ(neighbors[0].second, 2.5);

}

TEST(GraphListTest, NegativeWeightThrows) {
    GraphList g(3);
    EXPECT_ANY_THROW(g.addEdge(0, 1, -5.0));
    EXPECT_ANY_THROW(g.addEdge(0, 1, -0.1));
}

TEST(GraphListTest, ZeroWeightOk) {
    GraphList g(3);
    EXPECT_NO_THROW(g.addEdge(0, 1, 0.0));
}

TEST(GraphListTest, OverwriteEdge) {
    GraphList g(2);
    g.addEdge(0, 1, 5.0);
    g.addEdge(0, 1, 10.0);  

    auto neighbors = g.getNeighbors(0);
    EXPECT_EQ(neighbors.size(), 1);               
    EXPECT_DOUBLE_EQ(neighbors[0].first, 1);      
    EXPECT_DOUBLE_EQ(neighbors[0].second, 10.0);  

    auto neighbors2 = g.getNeighbors(1);
    EXPECT_EQ(neighbors2.size(), 1);             
    EXPECT_DOUBLE_EQ(neighbors2[0].first, 0);      
    EXPECT_DOUBLE_EQ(neighbors2[0].second, 10.0);  
}

TEST(GraphListTest, MultipleEdges) {
    GraphList g(4);
    g.addEdge(0, 1, 2.0);
    g.addEdge(0, 2, 3.0);
    g.addEdge(0, 3, 4.0);

    auto neighbors = g.getNeighbors(0);
    EXPECT_EQ(neighbors.size(), 3);
}