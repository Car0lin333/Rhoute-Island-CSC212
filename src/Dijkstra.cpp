#include "Dijkstra.h"
#include "MinHeap.h"
#include <climits>

DijkstraResult dijkstra(Graph graph, int start, int end){
    int numVertices = graph.vertices.size();

    std::vector<int> dist(numVertices, INT_MAX);    // shortest known walking time to each vertex
    std::vector<int> parent(numVertices, -1);        // to rebuild the path later, stores previous vertex used
    std::vector<bool> visited(numVertices, false); // keeps track of which vertices have already been explored

    dist[start] = 0;

    MinHeap pq;
    pq.insert(start, 0); // inserts the starting vertex into the min-heap with a distance of 0

    int explored = 0;

    while(!pq.isEmpty()){ // continues searching as long as there are vertices in the min-heap
        HeapNode current = pq.extractMin(); // go to the vertex with the smallest known distance

        // skip if we already found a better way here
        if(visited[current.vertexId]){ // checks if the current vertex has already been explored
            continue; // skips this vertex and moves to the next iteration of the loop
        }

        visited[current.vertexId] = true; // if place was visited changed from false to true
        explored++; // add to number explored to keep track

        // found it, stop looking
        if(current.vertexId == end){
            break;
        } // if found the end we want, we stop

        // check all neighbors
        for(const auto& edge : graph.adj[current.vertexId]){ // loops through every edge connected to the current vertex
            int newDist = dist[current.vertexId] + edge.Weight; // current cost to get where at plus the new distance to get to the next destination
            // adds current walking time to walking time needed to reach neighbor
            // if this path is faster, update it
            if(newDist < dist[edge.to]){ //if new shortest path found
                dist[edge.to] = newDist; // write it down
                parent[edge.to] = current.vertexId; // save new path
                pq.insert(edge.to, newDist); // inserting edge it's going to and the distance so its neighbors can be explored
            }
        }
    }

    DijkstraResult result;
    result.verticesExplored = explored;
    result.heapOps = pq.operations; // stores the number of heap operations performed during the search

    // rebuild path by walking backwards through parent
    if(visited[end]){
        int current = end;
        while(current != -1){ // continues until there are no more parent vertices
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

    return result; // returns the final path, total walking time, number of vertices explored, and number of heap operations
} // start at end, go to parent, then next parent, all the way until the start
