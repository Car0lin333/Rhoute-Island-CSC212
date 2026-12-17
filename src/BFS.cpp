#include "BFS.h"
#include <queue>

BFSResult bfs(Graph graph, int start, int end){
    int numVertices = graph.vertices.size(); // gets the total number of vertices in the graph

    std::vector<bool> visited(numVertices, false); // keeps track of which vertices have already been visited, originally all false
    std::vector<int> parent(numVertices, -1);       // keeps track of visited vertices to  to rebuild the path later

    std::queue<int> q;
    int queueOps = 0; // counts the number of push and pop operations performed on the queue
    q.push(start); // adds the starting vertex to the queue
    queueOps++; // increases the number of queue operations by 1
    visited[start] = true; // marks the starting vertex as visited

    int explored = 0; // counts how many vertices are explored by the algorithm

    while(!q.empty()){ // continues searching as long as there are vertices in the queue
        int current = q.front(); // gets the vertex at the front of the queue
        q.pop(); // removes the vertex from the front of the queue
        queueOps++; // increases the number of queue operations by 1
        explored++; // increases the number of explored vertices by 1

        // found it, stop looking
        if(current == end){ // checks if the current vertex is the destination
            break; // breaks out of the loop because the destination has been reached
        }

        // visit all neighbors
        for(const auto& edge : graph.adj[current]){ // loops through every edge connected to the current vertex
            if(!visited[edge.to]){ // checks if the neighboring vertex has not already been visited
                visited[edge.to] = true; // marks the neighboring vertex as visited so it is not added to the queue again
                parent[edge.to] = current;  // records the current vertex as the neighbor's parent so the path can be rebuilt later
                q.push(edge.to);  // adds the neighboring vertex to the back of the queue
                queueOps++;
            }
        }
    }

    BFSResult result;
    result.verticesExplored = explored;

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

        // add up the walking time along the path
        result.totalTime = 0;
        for(int i = 0; i < result.path.size() - 1; i++){
            int from = result.path[i];
            int to = result.path[i + 1];

            // find the edge weight between these two
            for(const auto& edge : graph.adj[from]){
                if(edge.to == to){
                    result.totalTime += edge.Weight;
                    break;
                }
            }
        }
    } else {
        // no path found
        result.totalTime = -1;
    }

    result.queueOps = queueOps; // stores the total number of queue operations performed
    return result;  // returns the path, total walking time, vertices explored, and queue operations
}
