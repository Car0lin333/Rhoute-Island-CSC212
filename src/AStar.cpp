#include "AStar.h"
#include "MinHeap.h"
#include <cmath>
#include <climits>

// estimates walking time between two points using straight-line distance
// assumes ~1.4 m/s walking speed (average person)
double heuristic(Vertex a, Vertex b){
    // rough conversion: 1 degree lat ~ 111000m, 1 degree lng ~ 85000m at this latitude
    double dx = (a.lng - b.lng) * 85000;
    double dy = (a.lat - b.lat) * 111000;
    double meters = sqrt(dx * dx + dy * dy);

    return meters / 1.4;  // time in seconds
}

AStarResult aStar(Graph graph, int start, int end){
    int numVertices = graph.vertices.size();

    std::vector<int> gScore(numVertices, INT_MAX);   // actual cost from start
    std::vector<int> parent(numVertices, -1);
    std::vector<bool> visited(numVertices, false);

    gScore[start] = 0;

    MinHeap pq;
    // f = g + h, but g is 0 at start so just use h
    int startH = (int)heuristic(graph.vertices[start], graph.vertices[end]);
    pq.insert(start, startH);

    int explored = 0;

    while(!pq.isEmpty()){
        HeapNode current = pq.extractMin();

        if(visited[current.vertexId]){
            continue;
        }

        visited[current.vertexId] = true;
        explored++;

        // found it, stop looking
        if(current.vertexId == end){
            break;
        }

        for(const auto& edge : graph.adj[current.vertexId]){
            int newG = gScore[current.vertexId] + edge.Weight;

            if(newG < gScore[edge.to]){
                gScore[edge.to] = newG;
                parent[edge.to] = current.vertexId;

                // f = actual cost so far + estimated cost to goal
                int h = (int)heuristic(graph.vertices[edge.to], graph.vertices[end]);
                int f = newG + h;
                pq.insert(edge.to, f);
            }
        }
    }

    AStarResult result;
    result.verticesExplored = explored;
    result.heapOps = pq.operations;

    // rebuild path by walking backwards through parent[]
    if(visited[end]){
        int current = end;
        while(current != -1){
            result.path.push_back(current);
            current = parent[current];
        }

        // path is backwards right now, flip it
        for(int i = 0; i < result.path.size() / 2; i++){
            int temp = result.path[i];
            result.path[i] = result.path[result.path.size() - 1 - i];
            result.path[result.path.size() - 1 - i] = temp;
        }

        result.totalTime = gScore[end];
    } else {
        result.totalTime = -1;
    }

    return result;
}
