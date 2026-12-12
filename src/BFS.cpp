#include "BFS.h"
#include <queue>

BFSResult bfs(Graph graph, int start, int end){
    int numVertices = graph.vertices.size();

    std::vector<bool> visited(numVertices, false);
    std::vector<int> parent(numVertices, -1);       // to rebuild the path later

    std::queue<int> q;
    int queueOps = 0;
    q.push(start);
    queueOps++;
    visited[start] = true;

    int explored = 0;

    while(!q.empty()){
        int current = q.front();
        q.pop();
        queueOps++;
        explored++;

        // found it, stop looking
        if(current == end){
            break;
        }

        // visit all neighbors
        for(const auto& edge : graph.adj[current]){
            if(!visited[edge.to]){
                visited[edge.to] = true;
                parent[edge.to] = current;
                q.push(edge.to);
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

    result.queueOps = queueOps;
    return result;
}
