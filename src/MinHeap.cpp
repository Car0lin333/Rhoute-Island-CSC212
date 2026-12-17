#include "MinHeap.h"

// inserts a new vertex and its cost into the min-heap
// increases the operation count and moves the new node up until it is in the correct position
void MinHeap::insert(int vertexId, int cost){
    operations++;
    heap.push_back({vertexId, cost});
    bubbleUp(heap.size() - 1);
}

// removes and returns the node with the smallest cost
HeapNode MinHeap::extractMin(){
    operations++;
    HeapNode min = heap[0];

    // move last element to the top then fix the heap
    heap[0] = heap[heap.size() - 1];
    heap.pop_back();

    // if the heap is not empty, moves the new root down to restore the min-heap property
    if(!heap.empty()){
        bubbleDown(0);
    }

    return min;
}

// checks whether the heap is empty
bool MinHeap::isEmpty(){
    return heap.empty();
}

// resets the number of heap operations to zero for benchmarking
void MinHeap::resetOps(){
    operations = 0;
}

// moves a node up the heap until its cost is no longer smaller than its parent's cost
void MinHeap::bubbleUp(int index){
    while(index > 0){     // continues moving up the heap until the node reaches the root or its correct position
        int parent = (index - 1) / 2;

        // if current node costs less than parent, swap them
        if(heap[index].cost < heap[parent].cost){
            HeapNode temp = heap[index];
            heap[index] = heap[parent];
            heap[parent] = temp;

            index = parent;
        } else {   // stops moving up because the node is already in the correct position
            break;
        }
    }
}

// moves a node down the heap until the min-heap property is restored
void MinHeap::bubbleDown(int index){
    int size = heap.size();

    // calculates the indices of the left and right children, initially assumes that the current node has the smallest cost
    while(true){
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int smallest = index;

        // checks whether the left or right child exists and has a smaller cost, determines which of the three nodes has the smallest cost
        if(left < size && heap[left].cost < heap[smallest].cost){
            smallest = left;
        }
        if(right < size && heap[right].cost < heap[smallest].cost){
            smallest = right;
        }

        if(smallest != index){ // if one of the children has a smaller cost, swaps it with the current node
            HeapNode temp = heap[index];
            heap[index] = heap[smallest];
            heap[smallest] = temp;

            index = smallest;  // updates the index to continue moving down the heap
        } else {
            break;  // stops moving down because the node is already in the correct position
        }
    }
}
