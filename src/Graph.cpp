#include "Graph.h"

void Graph::addVertex(int id, std::string location, double lat, double lng){
    vertices.push_back({id, location, lat, lng});
    adj.push_back({});                      // grow adj with vertices
     // adds an empty adjacency list for the new vertex to store its future connections
}

void Graph::addEdge(int from, int to, int weight){
    Edge e = {from, to, weight};  // creates an edge from the starting vertex to the destination vertex with the given walking time
    adj[from].push_back(e); // adds the edge to the starting vertex's adjacency list

    Edge revE = {to, from, weight};  // creates a reverse edge from the destination vertex back to the starting vertex with the same walking time
    adj[to].push_back(revE); // adds the reverse edge to the destination vertex's adjacency list so the path can be traveled in both directions
}
