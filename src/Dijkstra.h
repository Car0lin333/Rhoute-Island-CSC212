#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <vector>
#include "Graph.h"

struct DijkstraResult {
    std::vector<int> path;    // list of vertex ids from start to end
    int totalTime;            // shortest walking time in seconds
    int verticesExplored;     // how many vertices we visited
};


DijkstraResult dijkstra(Graph graph, int start, int end);

#endif // DIJKSTRA_H
