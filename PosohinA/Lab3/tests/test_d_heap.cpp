#include <gtest/gtest.h>
#include "../lib_heap/d_heap.h"

TEST(DHeapTest, EmptyHeap) {
    DHeap heap(10);
    EXPECT_TRUE(heap.isEmpty());
}


TEST(DHeapTest, InsertExtractSingle) {
    DHeap heap(10);
    heap.insert(0, 5.0);

    auto min = heap.extractMin();
    EXPECT_EQ(min.first, 0);           
    EXPECT_EQ(min.second, 5.0);   
    EXPECT_TRUE(heap.isEmpty());          
}

TEST(DHeapTest, InsertExtractMultiple) {
    DHeap heap(10);
    heap.insert(0, 5.0);   
    heap.insert(1, 3.0);   
    heap.insert(2, 7.0);
    heap.insert(3, 1.0);   
    heap.insert(4, 4.0);   

    auto min1 = heap.extractMin();
    EXPECT_EQ(min1.first, 3);              
    EXPECT_EQ(min1.second, 1.0);

    auto min2 = heap.extractMin();
    EXPECT_EQ(min2.first, 1);              
    EXPECT_EQ(min2.second, 3.0);

    auto min3 = heap.extractMin();
    EXPECT_EQ(min3.first, 4);             
    EXPECT_EQ(min3.second, 4.0);

    auto min4 = heap.extractMin();
    EXPECT_EQ(min4.first, 0);         
    EXPECT_EQ(min4.second, 5.0);

    auto min5 = heap.extractMin();
    EXPECT_EQ(min5.first, 2);            
    EXPECT_EQ(min5.second, 7.0);

    EXPECT_TRUE(heap.isEmpty());
}

TEST(DHeapTest, InsertSameKeys) {
    DHeap heap(10);
    heap.insert(0, 3.0);
    heap.insert(1, 3.0);

    auto min1 = heap.extractMin();
    auto min2 = heap.extractMin();

    EXPECT_EQ(min1.second, 3.0);
    EXPECT_EQ(min2.second, 3.0);
    EXPECT_TRUE(heap.isEmpty());
}

TEST(DHeapTest, DecreaseKeySimple) {
    DHeap heap(10);
    heap.insert(0, 10.0);
    heap.insert(1, 20.0);
    heap.insert(2, 30.0);

    heap.decreaseKey(2, 5.0);           

    auto min = heap.extractMin();
    EXPECT_EQ(min.first, 2);              
    EXPECT_EQ(min.second, 5.0);
}

TEST(DHeapTest, ExtractMinEmpty) {
    DHeap heap(10);
    EXPECT_ANY_THROW(heap.extractMin());
}

TEST(DHeapTest, InsertDuplicateVertex) {
    DHeap heap(10);
    heap.insert(0, 5.0);
    EXPECT_ANY_THROW(heap.insert(0, 10.0));
}


TEST(DHeapTest, InsertVertexOutOfRange) {
    DHeap heap(5);
    EXPECT_ANY_THROW(heap.insert(5, 1.0));
    EXPECT_ANY_THROW(heap.insert(10, 1.0));
    EXPECT_ANY_THROW(heap.insert(-1, 1.0));
}

TEST(DHeapTest, ExtractMinAfterEmpty) {
    DHeap heap(3);
    heap.insert(0, 1.0);
    heap.extractMin();
    EXPECT_ANY_THROW(heap.extractMin());
}

TEST(DHeapTest, DecreaseKeyMiddle) {
    DHeap heap(10);
    heap.insert(0, 10.0);
    heap.insert(1, 20.0);
    heap.insert(2, 30.0);
    heap.insert(3, 40.0);
    heap.insert(4, 50.0);                 

    heap.decreaseKey(4, 5.0);

    auto min = heap.extractMin();
    EXPECT_EQ(min.first, 4);
    EXPECT_EQ(min.second, 5.0);
}

TEST(DHeapTest, SingleVertexDecreaseKey) {
    DHeap heap(10);
    heap.insert(0, 10.0);
    heap.decreaseKey(0, 1.0);

    auto min = heap.extractMin();
    EXPECT_EQ(min.first, 0);
    EXPECT_DOUBLE_EQ(min.second, 1.0);
}