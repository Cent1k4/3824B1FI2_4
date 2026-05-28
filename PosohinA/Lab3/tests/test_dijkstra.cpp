#include <gtest/gtest.h>
#include "../lib_dijkstra/dijkstra.h"
#include "../lib_graph/graph_list.h"
#include "../lib_heap/d_heap.h"

TEST(DijkstraTest, SimpleGraph) {
    GraphList g(4);
    g.addEdge(0, 1, 5);
    g.addEdge(0, 2, 3);  
    g.addEdge(1, 3, 2);  
    g.addEdge(2, 3, 1);   

    DHeap heap(4);
    DijkstraResult result = runDijkstra(g, 0, std::make_unique<DHeap>(4));

    EXPECT_EQ(result.distance[0], 0);
    EXPECT_EQ(result.distance[1], 5);
    EXPECT_EQ(result.distance[2], 3);
    EXPECT_EQ(result.distance[3], 4);  
}

TEST(DijkstraTest, GetPathSimple) {
    GraphList g(4);
    g.addEdge(0, 1, 5);
    g.addEdge(0, 2, 3);
    g.addEdge(1, 3, 2);
    g.addEdge(2, 3, 1);

    DijkstraResult result = runDijkstra(g, 0, std::make_unique<DHeap>(4));

    std::vector<int> path = getPath(result, 3);
    ASSERT_EQ(path.size(), 3);       
    EXPECT_EQ(path[0], 0);          
    EXPECT_EQ(path[1], 2);            
    EXPECT_EQ(path[2], 3);
}

TEST(DijkstraTest, GetDistance) {
    GraphList g(4);
    g.addEdge(0, 1, 5);
    g.addEdge(0, 2, 3);
    g.addEdge(1, 3, 2);
    g.addEdge(2, 3, 1);

    DijkstraResult result = runDijkstra(g, 0, std::make_unique<DHeap>(4));

    EXPECT_EQ(getDistance(result, 0), 0);  
    EXPECT_EQ(getDistance(result, 1), 5);   
    EXPECT_EQ(getDistance(result, 2), 3);   
    EXPECT_EQ(getDistance(result, 3), 4);
}

TEST(DijkstraTest, ParentCorrectness) {
    GraphList g(4);
    g.addEdge(0, 1, 5);
    g.addEdge(0, 2, 3);
    g.addEdge(1, 3, 2);
    g.addEdge(2, 3, 1);

    DijkstraResult result = runDijkstra(g, 0, std::make_unique<DHeap>(4));

    EXPECT_EQ(result.parent[0], -1);
    EXPECT_EQ(result.parent[1], 0);
    EXPECT_EQ(result.parent[2], 0); 
    EXPECT_EQ(result.parent[3], 2);
}

TEST(DijkstraTest, UnreachableVertex) {
    GraphList g(5);
    g.addEdge(0, 1, 5);
    g.addEdge(2, 3, 3);  


    DijkstraResult result = runDijkstra(g, 0, std::make_unique<DHeap>(5));

    const double INF = std::numeric_limits<double>::infinity();

    EXPECT_EQ(result.distance[0], 0);
    EXPECT_EQ(result.distance[1], 5);
    EXPECT_EQ(result.distance[2], INF); 
    EXPECT_EQ(result.distance[3], INF); 
    EXPECT_EQ(result.distance[4], INF); 
}

TEST(DijkstraTest, SingleVertexGraph) {
    GraphList g(1);

    DijkstraResult result = runDijkstra(g, 0, std::make_unique<DHeap>(1));

    EXPECT_DOUBLE_EQ(result.distance[0], 0);
    EXPECT_EQ(result.parent[0], -1);

    std::vector<int> path = getPath(result, 0);
    ASSERT_EQ(path.size(), 1);
    EXPECT_EQ(path[0], 0);
}

TEST(DijkstraTest, EmptyGraph) {
    GraphList g(0);
    EXPECT_ANY_THROW(runDijkstra(g, 0, std::make_unique<DHeap>(0)));
}


TEST(DijkstraTest, StartOutOfRange) {
    GraphList g(3);
    EXPECT_ANY_THROW(runDijkstra(g, -1, std::make_unique<DHeap>(3)));   
    EXPECT_ANY_THROW(runDijkstra(g, 3, std::make_unique<DHeap>(3)));   
    EXPECT_ANY_THROW(runDijkstra(g, 10, std::make_unique<DHeap>(3))); 
}


TEST(DijkstraTest, GetPathOutOfRange) {
    GraphList g(3);
    g.addEdge(0, 1, 5);

    DijkstraResult result = runDijkstra(g, 0, std::make_unique<DHeap>(3));

    EXPECT_ANY_THROW(getPath(result, -1)); 
    EXPECT_ANY_THROW(getPath(result, 3));  
    EXPECT_ANY_THROW(getPath(result, 100));
}