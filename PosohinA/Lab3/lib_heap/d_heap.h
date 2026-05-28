#ifndef LIB_HEAP_D_HEAP_H
#define LIB_HEAP_D_HEAP_H
#include<vector>
#include"priority_queue.h"

class DHeap : public PriorityQueue {
private:
    std::vector<std::pair<int, double>> heap;  
    std::vector<int> positions;                                            

    void siftUp(int);
    void siftDown(int);

public:
    DHeap(int);
    void insert(int, double) override;
    std::pair<int, double> extractMin() override;
    void decreaseKey(int, double) override;
    bool isEmpty() const override;
};
#endif // !LIB_HEAP_D_HEAP_H
