#include <gtest/gtest.h>
#include "../lib_dijkstra/connectivity.h"
#include "../lib_graph/graph_list.h"

TEST(ConnectivityTest, ConnectedGraph) {
    GraphList g(4);
    g.addEdge(0, 1, 1);
    g.addEdge(0, 2, 1);
    g.addEdge(1, 3, 1);
    g.addEdge(2, 3, 1);

    auto unreachable = findUnreachableVertices(g, 0);
    EXPECT_TRUE(unreachable.empty());
    EXPECT_TRUE(isConnected(g, 0));
}

TEST(ConnectivityTest, DisconnectedGraph) {
    GraphList g(4);
    g.addEdge(0, 1, 1);
    g.addEdge(2, 3, 1);

    auto unreachable = findUnreachableVertices(g, 0);
    EXPECT_EQ(unreachable.size(), 2);
    EXPECT_FALSE(isConnected(g, 0));
}


TEST(ConnectivityTest, IsolatedVertex) {
    GraphList g(5);
    g.addEdge(0, 1, 1);
    g.addEdge(1, 2, 1);
    g.addEdge(2, 3, 1);

    auto unreachable = findUnreachableVertices(g, 0);
    EXPECT_EQ(unreachable.size(), 1);
    EXPECT_EQ(unreachable[0], 4);
}

TEST(ConnectivityTest, SingleVertex) {
    GraphList g(1);
    auto unreachable = findUnreachableVertices(g, 0);
    EXPECT_TRUE(unreachable.empty());
}

TEST(ConnectivityTest, TwoVerticesDisconnected) {
    GraphList g(2);
    auto unreachable = findUnreachableVertices(g, 0);
    EXPECT_EQ(unreachable.size(), 1);
    EXPECT_EQ(unreachable[0], 1);
}