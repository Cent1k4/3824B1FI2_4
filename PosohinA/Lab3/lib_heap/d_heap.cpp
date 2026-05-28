#include "../lib_heap/d_heap.h"


DHeap::DHeap(int maxVer) {
    positions.resize(maxVer);
    for (int i = 0; i < maxVer; i++)
        positions[i] = -1;
}

void DHeap::insert(int vertex, double key) {
    if (vertex < 0 || vertex >= positions.size())
        throw std::logic_error("Vertex index out of range");
    
    if (positions[vertex] != -1) 
        throw std::logic_error("Vertex already in heap");

    heap.push_back({ vertex, key });
    int idx = heap.size() - 1;
    positions[vertex] = idx;
    siftUp(idx);
}

std::pair<int, double> DHeap::extractMin() {
    if (heap.empty()) 
        throw std::logic_error("Heap is empty");

    auto min = heap[0];           
    positions[min.first] = -1;   

    heap[0] = heap.back();     
    heap.pop_back();

    if (!heap.empty()) {
        positions[heap[0].first] = 0;
        siftDown(0);      
    }

    return min;
}

void DHeap::decreaseKey(int vertex, double nKey) {
    int idx = positions[vertex];
    if (idx == -1) 
        throw std::logic_error("Vertex already in heap");

    if (nKey > heap[idx].second)
        throw std::logic_error("New key is larger than current key");
    
    heap[idx].second = nKey;
    siftUp(idx); 
}

bool DHeap::isEmpty() const {
    return heap.empty();
}

void DHeap::siftUp(int idx) {
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        if (heap[idx].second < heap[parent].second) {
            std::swap(heap[idx], heap[parent]);
            positions[heap[idx].first] = idx;
            positions[heap[parent].first] = parent;
            idx = parent;
        }
        else 
            break;
        
    }
}

void DHeap::siftDown(int idx) {
    int size = heap.size();
    while (true) {
        int minIdx = idx;
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;

        if (left < size && heap[left].second < heap[minIdx].second) 
            minIdx = left;
        
        if (right < size && heap[right].second < heap[minIdx].second) 
            minIdx = right;

        if (minIdx != idx) {
            std::swap(heap[idx], heap[minIdx]);
            positions[heap[idx].first] = idx;
            positions[heap[minIdx].first] = minIdx;
            idx = minIdx;
        }
        else 
            break;
        
    }
}