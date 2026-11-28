#ifndef MINHEAP_H
#define MINHEAP_H

#include <vector>

struct HeapNode {
    int vertexId;
    int cost;     // walking time in seconds
};


class MinHeap{
public:
    // the actual heap stored as a vector
    std::vector<HeapNode> heap;

    void insert(int vertexId, int cost);
    HeapNode extractMin();
    bool isEmpty();

private:
    void bubbleUp(int index);
    void bubbleDown(int index);
};

#endif // MINHEAP_H
