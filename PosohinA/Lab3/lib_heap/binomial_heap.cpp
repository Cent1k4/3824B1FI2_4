#include"../lib_heap/binomial_heap.h"

Node::Node(int i, double k): vertex(i), key(k), degree(0), parent(nullptr), child(nullptr), sibling(nullptr) {}

BinomialHeap::BinomialHeap(int maxVer) : head(nullptr) {
    nodePointers.resize(maxVer);
    for (int i = 0; i < maxVer; i++)
        nodePointers[i] = nullptr;
}

BinomialHeap::~BinomialHeap() {
    while (!isEmpty())
        extractMin();
}

void BinomialHeap::insert(int vertex, double key) {
    if (vertex < 0 || vertex >= nodePointers.size()) {
        throw std::logic_error("Vertex index out of range");
    }
    if (nodePointers[vertex] != nullptr) {
        throw std::logic_error("Vertex already in heap");
    }

    Node* newNode = new Node(vertex, key);
    nodePointers[vertex] = newNode;

    head = merge(head, newNode);
}

Node* BinomialHeap::merge(Node* h1, Node* h2) {
    if (h1 == nullptr) 
        return h2;

    if (h2 == nullptr) 
        return h1;

    Node* result = nullptr;
    Node** tail = &result;

    while (h1 != nullptr && h2 != nullptr) {
        if (h1->degree <= h2->degree) {
            *tail = h1;
            h1 = h1->sibling;
        }
        else {
            *tail = h2;
            h2 = h2->sibling;
        }
        tail = &((*tail)->sibling);
    }

    if (h1 != nullptr) 
        *tail = h1;
    else 
        *tail = h2;

    return result;
}

void BinomialHeap::link(Node* y, Node* z) {
    if (y->key < z->key)
        std::swap(y, z);
    
    y->parent = z;
    y->sibling = z->child;
    z->child = y;
    z->degree++;
}

void BinomialHeap::consolidate() {
    if (head == nullptr) return;

    int maxDegree = 0;
    int n = nodePointers.size();
    while (n > 1) {
        n /= 2;
        maxDegree++;
    }
    maxDegree += 2;

    std::vector<Node*> degreeTable(maxDegree, nullptr);

    Node* curr = head;
    while (curr != nullptr) {
        Node* next = curr->sibling;
        int d = curr->degree;

        while (degreeTable[d] != nullptr) {
            Node* same = degreeTable[d];

            link(curr, same);

            if (curr->key > same->key)
                curr = same; 

            degreeTable[d] = nullptr;
            d++;
        }

        degreeTable[d] = curr;
        curr = next;
    }

    head = nullptr;
    for (int i = 0; i < maxDegree; i++) {
        if (degreeTable[i] != nullptr) {
            degreeTable[i]->sibling = head;
            head = degreeTable[i];
        }
    }

    Node* sorted = nullptr;
    curr = head;
    while (curr != nullptr) {
        Node* next = curr->sibling;
        curr->sibling = nullptr;
        sorted = merge(sorted, curr);
        curr = next;
    }
    head = sorted;
}
std::pair<int, double> BinomialHeap::extractMin() {
    if (head == nullptr) 
        throw std::logic_error("Heap is empty");
    

    Node* minNode = findMinNode();

    if (head == minNode) 
        head = head->sibling;
    
    else {
        Node* prev = head;
        while (prev->sibling != minNode) 
            prev = prev->sibling;
        
        prev->sibling = minNode->sibling;
    }

    int minVertex = minNode->vertex;
    double minKey = minNode->key;
    nodePointers[minVertex] = nullptr;

    Node* childHeap = reverseChildren(minNode->child);

    head = merge(head, childHeap);

    if (head != nullptr)
        consolidate();

    delete minNode;
    return { minVertex, minKey };
}

void BinomialHeap::decreaseKey(int vertex, double newKey) {
    if (vertex < 0 || vertex >= nodePointers.size()) 
        throw std::out_of_range("Vertex index out of range");

    Node* node = nodePointers[vertex];
    if (node == nullptr) 
        throw std::logic_error("Vertex not in heap");
    

    if (newKey > node->key) 
        throw std::logic_error("New key is larger than current key");
    

    node->key = newKey;
    bubbleUp(node);
}

void BinomialHeap::bubbleUp(Node* node) {
    while (node->parent != nullptr && node->key < node->parent->key) {
        std::swap(node->vertex, node->parent->vertex);
        std::swap(node->key, node->parent->key);

        nodePointers[node->vertex] = node;
        nodePointers[node->parent->vertex] = node->parent;

        node = node->parent;
    }
}

Node* BinomialHeap::findMinNode() {
    Node* minNode = head;
    Node* curr = head->sibling;
    while (curr != nullptr) {
        if (curr->key < minNode->key) 
            minNode = curr;
        
        curr = curr->sibling;
    }
    return minNode;
}

Node* BinomialHeap::reverseChildren(Node* child) {
    Node* prev = nullptr;
    Node* curr = child;
    while (curr != nullptr) {
        Node* next = curr->sibling;
        curr->sibling = prev;
        curr->parent = nullptr;
        prev = curr;
        curr = next;
    }
    return prev;
}

bool BinomialHeap::isEmpty() const {
    return head == nullptr;
}