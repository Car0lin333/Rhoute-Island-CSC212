#include "Dijkstra.h"
#include "MinHeap.h"
#include <climits>

DijkstraResult dijkstra(Graph graph, int start, int end){
    int numVertices = graph.vertices.size();

    std::vector<int> dist(numVertices, INT_MAX);    // shortest time to each vertex
    std::vector<int> parent(numVertices, -1);        // to rebuild the path later
    std::vector<bool> visited(numVertices, false);

    dist[start] = 0;

    MinHeap pq;
    pq.insert(start, 0);

    int explored = 0;

    while(!pq.isEmpty()){
        HeapNode current = pq.extractMin();

        // skip if we already found a better way here
        if(visited[current.vertexId]){
            continue;
        }

        visited[current.vertexId] = true;
        explored++;

        // found it, stop looking
        if(current.vertexId == end){
            break;
        }

        // check all neighbors
        for(const auto& edge : graph.adj[current.vertexId]){
            int newDist = dist[current.vertexId] + edge.Weight;

            // if this path is faster, update it
            if(newDist < dist[edge.to]){
                dist[edge.to] = newDist;
                parent[edge.to] = current.vertexId;
                pq.insert(edge.to, newDist);
            }
        }
    }

    DijkstraResult result;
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

        result.totalTime = dist[end];
    } else {
        // no path found
        result.totalTime = -1;
    }

    return result;
}
