#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <vector>
#include "Graph.h"

struct DijkstraResult {
    std::vector<int> path;  // vertex ids from start to end
    int totalTime;          // shortest walking time in seconds
    int verticesExplored;
    int heapOps;            // insert + extractMin count
};

DijkstraResult dijkstra(Graph graph, int start, int end);

#endif // DIJKSTRA_H
