#ifndef LIB_HEAP_PRIORITY_QUEUE_H
#define LIB_HEAP_PRIORITY_QUEUE_H
#include <utility>
#include <stdexcept>

class PriorityQueue {
public:
    virtual ~PriorityQueue() = default;
    virtual void insert(int, double) = 0;
    virtual std::pair<int, double> extractMin() = 0;
    virtual void decreaseKey(int, double) = 0;
    virtual bool isEmpty() const = 0;
};

#endif // !LIB_HEAP_PRIORITY_QUEUE_H
