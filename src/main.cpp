#include <iostream>
#include "Graph.h"
#include "MinHeap.h"
#include "BFS.h"
#include "Dijkstra.h"
#include "AStar.h"

int main() {
    Graph uriMap;

    // rough lat/lng for URI campus locations
    uriMap.addVertex(0, "The Quad",        41.4862, -71.5262);
    uriMap.addVertex(1, "Library",          41.4845, -71.5281);
    uriMap.addVertex(2, "Student Union",    41.4878, -71.5285);
    uriMap.addVertex(3, "Hope Commons",     41.4890, -71.5300);

    // Quad <-> Library: 120s
    uriMap.addEdge(0, 1, 120);
    // Quad <-> Student Union: 90s
    uriMap.addEdge(0, 2, 90);
    // Library <-> Student Union: 180s
    uriMap.addEdge(1, 2, 180);
    // Student Union <-> Hope Commons: 60s
    uriMap.addEdge(2, 3, 60);

    std::cout << "Rhoute Island Graph Population Test\n";
    std::cout << "------------------------------------\n";

    // 3. Verify the population by printing neighbors
    for (const auto& vertex : uriMap.vertices) {
        std::cout << "Location: " << vertex.location << " (ID: " << vertex.id << ")\n";
        std::cout << "  Paths to: ";

        const auto& neighbors = uriMap.adj[vertex.id];
        for (const auto& edge : neighbors) {
            std::cout << "[" << uriMap.vertices[edge.to].location << " - " << edge.Weight << "s] ";
        }
        std::cout << "\n\n";
    }

    // --- Min-Heap Test ---
    std::cout << "Min-Heap Test\n";
    std::cout << "------------------------------------\n";

    MinHeap pq;
    pq.insert(2, 180);
    pq.insert(3, 60);
    pq.insert(0, 120);
    pq.insert(1, 90);

    std::cout << "Extracting in order of lowest cost:\n";
    while(!pq.isEmpty()){
        HeapNode n = pq.extractMin();
        std::cout << "  Vertex " << n.vertexId
                  << " (" << uriMap.vertices[n.vertexId].location
                  << ") - " << n.cost << "s\n";
    }

    // --- BFS Test ---
    std::cout << "\nBFS Test (The Quad -> Hope Commons)\n";
    std::cout << "------------------------------------\n";

    BFSResult bfsResult = bfs(uriMap, 0, 3);

    std::cout << "Path: ";
    for(int i = 0; i < bfsResult.path.size(); i++){
        std::cout << uriMap.vertices[bfsResult.path[i]].location;
        if(i < bfsResult.path.size() - 1){
            std::cout << " -> ";
        }
    }
    std::cout << "\n";
    std::cout << "Total walking time: " << bfsResult.totalTime << "s\n";
    std::cout << "Vertices explored: " << bfsResult.verticesExplored << "\n";

    // --- Dijkstra Test ---
    std::cout << "\nDijkstra Test (The Quad -> Hope Commons)\n";
    std::cout << "------------------------------------\n";

    DijkstraResult dijResult = dijkstra(uriMap, 0, 3);

    std::cout << "Path: ";
    for(int i = 0; i < dijResult.path.size(); i++){
        std::cout << uriMap.vertices[dijResult.path[i]].location;
        if(i < dijResult.path.size() - 1){
            std::cout << " -> ";
        }
    }
    std::cout << "\n";
    std::cout << "Total walking time: " << dijResult.totalTime << "s\n";
    std::cout << "Vertices explored: " << dijResult.verticesExplored << "\n";

    // --- A* Test ---
    std::cout << "\nA* Test (The Quad -> Hope Commons)\n";
    std::cout << "------------------------------------\n";

    AStarResult aResult = aStar(uriMap, 0, 3);

    std::cout << "Path: ";
    for(int i = 0; i < aResult.path.size(); i++){
        std::cout << uriMap.vertices[aResult.path[i]].location;
        if(i < aResult.path.size() - 1){
            std::cout << " -> ";
        }
    }
    std::cout << "\n";
    std::cout << "Total walking time: " << aResult.totalTime << "s\n";
    std::cout << "Vertices explored: " << aResult.verticesExplored << "\n";

    return 0;
}
