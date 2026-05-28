#ifndef LIB_HEAP_BINOMIAL_HEAP_H
#define LIB_HEAP_BINOMIAL_HEAP_H
#include<vector>
#include <cmath>
#include"../lib_heap/priority_queue.h"

struct Node {
    int vertex;
    double key;
    int degree;
    Node* parent, * sibling, * child;

    Node(int, double);
};

class BinomialHeap : public PriorityQueue {
private:
    Node* head;
    std::vector<Node*> nodePointers;     
    Node* merge(Node*, Node* );
    void link(Node*, Node* );
    void consolidate();
    Node* reverseChildren(Node*);
    void bubbleUp(Node*);
    Node* findMinNode();

public:
    BinomialHeap(int);
    ~BinomialHeap();

    void insert(int, double) override;
    std::pair<int, double> extractMin() override;
    void decreaseKey(int, double) override;
    bool isEmpty() const override;
};

#endif // !LIB_HEAP_BINOMIAL_HEAP_H
