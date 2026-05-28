#include <gtest/gtest.h>
#include "../lib_heap/binomial_heap.h"

TEST(BinomialHeapTest, EmptyHeap) {
    BinomialHeap heap(10);
    EXPECT_TRUE(heap.isEmpty());
}

TEST(BinomialHeapTest, InsertExtractSingle) {
    BinomialHeap heap(10);
    heap.insert(0, 5.0);

    auto min = heap.extractMin();
    EXPECT_EQ(min.first, 0);
    EXPECT_EQ(min.second, 5.0);
    EXPECT_TRUE(heap.isEmpty());
}

TEST(BinomialHeapTest, InsertSameKeys) {
    BinomialHeap heap(10);
    heap.insert(0, 3.0);
    heap.insert(1, 3.0);

    auto min1 = heap.extractMin();
    auto min2 = heap.extractMin();

    EXPECT_EQ(min1.second, 3.0);
    EXPECT_EQ(min2.second, 3.0);
    EXPECT_TRUE(heap.isEmpty());
}

TEST(BinomialHeapTest, DecreaseKeySimple) {
    BinomialHeap heap(10);
    heap.insert(0, 10.0);
    heap.insert(1, 20.0);
    heap.insert(2, 30.0); 

    heap.decreaseKey(2, 5.0);

    auto min = heap.extractMin();
    EXPECT_EQ(min.first, 2); 
    EXPECT_EQ(min.second, 5.0);
}

TEST(BinomialHeapTest, ExtractMinEmpty) {
    BinomialHeap heap(10);
    EXPECT_ANY_THROW(heap.extractMin());
}

TEST(BinomialHeapTest, InsertDuplicateVertex) {
    BinomialHeap heap(10);
    heap.insert(0, 5.0);
    EXPECT_ANY_THROW(heap.insert(0, 10.0));
}

TEST(BinomialHeapTest, DecreaseKeyNotInHeap) {
    BinomialHeap heap(10);
    heap.insert(0, 5.0);
    EXPECT_ANY_THROW(heap.decreaseKey(1, 3.0));
}

TEST(BinomialHeapTest, DecreaseKeyLargerKey) {
    BinomialHeap heap(10);
    heap.insert(0, 5.0);
    EXPECT_ANY_THROW(heap.decreaseKey(0, 10.0));
}

TEST(BinomialHeapTest, InsertVertexOutOfRange) {
    BinomialHeap heap(5); 
    EXPECT_ANY_THROW(heap.insert(5, 1.0));
    EXPECT_ANY_THROW(heap.insert(-1, 1.0)); 
}

TEST(BinomialHeapTest, DecreaseKeyOutOfRange) {
    BinomialHeap heap(5);
    heap.insert(0, 5.0);
    EXPECT_ANY_THROW(heap.decreaseKey(5, 1.0));
    EXPECT_ANY_THROW(heap.decreaseKey(-1, 1.0));
}

TEST(BinomialHeapTest, ExtractMinTwice) {
    BinomialHeap heap(3);
    heap.insert(0, 1.0);
    heap.extractMin();
    EXPECT_ANY_THROW(heap.extractMin());
}


TEST(BinomialHeapTest, ReinsertAfterExtract) {
    BinomialHeap heap(10);
    heap.insert(0, 10.0);
    heap.extractMin();  

    heap.insert(0, 5.0); 

    auto min = heap.extractMin();
    EXPECT_EQ(min.first, 0);
    EXPECT_EQ(min.second, 5.0);
}


TEST(BinomialHeapTest, MultipleDegrees) {
    BinomialHeap heap(20);


    for (int i = 0; i < 16; i++) 
        heap.insert(i, 16 - i);
    

    for (int i = 0; i < 16; i++) {
        auto min = heap.extractMin();
        EXPECT_DOUBLE_EQ(min.second, i + 1);
    }
    EXPECT_TRUE(heap.isEmpty());
}

TEST(BinomialHeapTest, DestructorOk) {
    BinomialHeap* heap = new BinomialHeap(10);
    heap->insert(0, 1.0);
    heap->insert(1, 2.0);
    heap->insert(2, 3.0);

    EXPECT_NO_THROW(delete heap);
}