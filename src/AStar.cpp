#include "AStar.h"
#include "MinHeap.h"
#include <cmath>
#include <climits>

// estimates walking time between two points using straight-line distance
// uses a conservative speed so the heuristic stays admissible (never overestimates)
double heuristic(Vertex a, Vertex b){
    // rough conversion: 1 degree lat ~ 111000m, 1 degree lng ~ 85000m at this latitude
    double dx = (a.lng - b.lng) * 85000; // calculates horizontal distance in meters
    double dy = (a.lat - b.lat) * 111000; // calculates vertical distance in meters
    double meters = sqrt(dx * dx + dy * dy); // uses pythagorean theorem to find line distance

    // 3.5 m/s is a conservative overestimate of the fastest real walking speed observed
    // in the edge data (~3.376 m/s), ensuring the heuristic never overestimates (admissible).
    return meters / 3.5;  // time in seconds
}

AStarResult aStar(Graph graph, int start, int end){ //// takes in the graph, starting vertex, and destination vertex
    int numVertices = graph.vertices.size(); // gets the total number of vertices in the graph

    std::vector<int> gScore(numVertices, INT_MAX);   // actual cost from start, stores the shortest known travel time from the start to each vertex; initially infinity
    std::vector<int> parent(numVertices, -1); // stores the previous vertex used to reach each vertex, initially -1 because there is no parent yet
    std::vector<bool> visited(numVertices, false); // keeps track of which vertices have already been explored

    gScore[start] = 0; // the travel time from the starting location to itself is 0

    MinHeap pq;
    // f = g + h, but g is 0 at start so just use h
    int startH = (int)heuristic(graph.vertices[start], graph.vertices[end]); // estimates the walking time from the start to the destination and converts it to an integer
    pq.insert(start, startH);

    int explored = 0;

    while(!pq.isEmpty()){  // continues searching as long as there are vertices in the min-heap
        HeapNode current = pq.extractMin(); // removes and returns the vertex with the smallest estimated total travel time

        if(visited[current.vertexId]){
            continue; // skips the already explored vertex and moves to the next iteration of the loop
        }

        visited[current.vertexId] = true; // marks the current vertex as explored
        explored++; // increases the number of explored vertices by 1

        // found it, stop looking
        if(current.vertexId == end){
            break; // stops searching because the destination has been reached, current vertex is destination
        }

        for(const auto& edge : graph.adj[current.vertexId]){ // loops through every edge connected to the current vertex
            int newG = gScore[current.vertexId] + edge.Weight; // calculates the actual travel time from the start to the neighboring vertex through the current vertex

            if(newG < gScore[edge.to]){ // checks if this new route is faster than the previously known route to the neighboring vertex
                gScore[edge.to] = newG; // updates the neighboring vertex with the new shortest known travel time
                parent[edge.to] = current.vertexId; // records the current vertex as the neighbor's parent so the path can be rebuilt later

                // f = actual cost so far + estimated cost to goal
                int h = (int)heuristic(graph.vertices[edge.to], graph.vertices[end]); // estimates the remaining walking time from the neighboring vertex to the destination
                int f = newG + h; // calculates the estimated total travel time from the start to the destination through this neighbor
                pq.insert(edge.to, f); // inserts the neighboring vertex into the min-heap using its f-score as its priority
            }
        }
    }

    AStarResult result; // creates an object to store the results of the A* algorithm
    result.verticesExplored = explored; // stores the total number of vertices explored during the search
    result.heapOps = pq.operations; // stores the total number of heap operations performed

    // rebuild path by walking backwards through parent[]
    if(visited[end]){ // checks if the destination was successfully reached
        int current = end; // Starts rebuilding the path from the destination
        while(current != -1){ // continues until there are no more parent vertices

            result.path.push_back(current); // adds the current vertex to the path
            current = parent[current]; // moves backwards to the previous vertex in the route
        }

        // path is backwards right now, flip it
        for(int i = 0; i < result.path.size() / 2; i++){ // loops through the first half of the path to reverse it
            int temp = result.path[i];
            result.path[i] = result.path[result.path.size() - 1 - i];
            result.path[result.path.size() - 1 - i] = temp;
        }

        result.totalTime = gScore[end];  // stores the total travel time from the starting location to the destination
    } else { // runs if the destination could not be reached
        result.totalTime = -1; // uses -1 to show no valid route was found
    }

    return result; // returns the path, total travel time, vertices explored, and heap operations
}
