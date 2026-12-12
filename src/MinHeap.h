#ifndef MINHEAP_H
#define MINHEAP_H

#include <vector>

struct HeapNode {
    int vertexId;
    int cost;  // walking time in seconds
};

class MinHeap{
public:
    std::vector<HeapNode> heap;

    void insert(int vertexId, int cost);
    HeapNode extractMin();
    bool isEmpty();

    int operations = 0;  // tracks insert + extractMin calls
    void resetOps();

private:
    void bubbleUp(int index);
    void bubbleDown(int index);
};

#endif // MINHEAP_H
