#ifndef ASTAR_H
#define ASTAR_H

#include <vector>
#include "Graph.h"

struct AStarResult {
    std::vector<int> path;  // vertex ids from start to end
    int totalTime;          // shortest walking time in seconds
    int verticesExplored;
    int heapOps;            // insert + extractMin count
};

AStarResult aStar(Graph graph, int start, int end);

#endif // ASTAR_H
