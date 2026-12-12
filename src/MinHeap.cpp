#include "MinHeap.h"

void MinHeap::insert(int vertexId, int cost){
    operations++;
    heap.push_back({vertexId, cost});
    bubbleUp(heap.size() - 1);
}

HeapNode MinHeap::extractMin(){
    operations++;
    HeapNode min = heap[0];

    // move last element to the top then fix the heap
    heap[0] = heap[heap.size() - 1];
    heap.pop_back();

    if(!heap.empty()){
        bubbleDown(0);
    }

    return min;
}

bool MinHeap::isEmpty(){
    return heap.empty();
}

void MinHeap::resetOps(){
    operations = 0;
}

void MinHeap::bubbleUp(int index){
    while(index > 0){
        int parent = (index - 1) / 2;

        // if current node costs less than parent, swap them
        if(heap[index].cost < heap[parent].cost){
            HeapNode temp = heap[index];
            heap[index] = heap[parent];
            heap[parent] = temp;

            index = parent;
        } else {
            break;
        }
    }
}

void MinHeap::bubbleDown(int index){
    int size = heap.size();

    while(true){
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int smallest = index;

        if(left < size && heap[left].cost < heap[smallest].cost){
            smallest = left;
        }
        if(right < size && heap[right].cost < heap[smallest].cost){
            smallest = right;
        }

        if(smallest != index){
            HeapNode temp = heap[index];
            heap[index] = heap[smallest];
            heap[smallest] = temp;

            index = smallest;
        } else {
            break;
        }
    }
}
