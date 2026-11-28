#ifndef BFS_H
#define BFS_H

#include <vector>
#include "Graph.h"

struct BFSResult {
    std::vector<int> path;    // list of vertex ids from start to end
    int totalTime;            // total walking time along the path
    int verticesExplored;     // how many vertices we visited
};


BFSResult bfs(Graph graph, int start, int end);

#endif // BFS_H
