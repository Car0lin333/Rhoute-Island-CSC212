#ifndef BFS_H
#define BFS_H

#include <vector>
#include "Graph.h"

struct BFSResult {
    std::vector<int> path;  // vertex ids from start to end
    int totalTime;          // walking time along the path
    int verticesExplored;
    int queueOps;           // push + pop count
};

BFSResult bfs(Graph graph, int start, int end);

#endif // BFS_H
