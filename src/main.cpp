#include <iostream>
#include <chrono>
#include <fstream>
#include "Graph.h"
#include "MinHeap.h"
#include "BFS.h"
#include "Dijkstra.h"
#include "AStar.h"

// prints the path so we don't have to repeat this loop 3 times
void printPath(Graph& g, std::vector<int>& path){
    for(int i = 0; i < (int)path.size(); i++){
        std::cout << g.vertices[path[i]].location;
        if(i < (int)path.size() - 1) std::cout << " -> ";
    }
    std::cout << "\n";
}

int main() {
    Graph uriMap;

    // campus locations with rough lat/lng for the A* heuristic
    uriMap.addVertex(0, "Hope Commons", 41.4870, -71.5253);
    uriMap.addVertex(1, "Library", 41.4845, -71.5281);
    uriMap.addVertex(2, "White Hall", 41.4830, -71.5305);
    uriMap.addVertex(3, "Fascitelli Gym", 41.4878, -71.5240);
    uriMap.addVertex(4, "Butterfield Dining Hall", 41.4855, -71.5225);
    uriMap.addVertex(5, "Health Services", 41.4863, -71.5235);
    uriMap.addVertex(6, "Memorial Union", 41.4862, -71.5285);
    uriMap.addVertex(7, "Keaney Lot", 41.4840, -71.5205);
    uriMap.addVertex(8, "Quad", 41.4848, -71.5270);
    uriMap.addVertex(9, "Fine Arts Center", 41.4835, -71.5300);
    uriMap.addVertex(10, "Emporium", 41.4825, -71.5280);
    uriMap.addVertex(11, "Fascitelli Engineering", 41.4838, -71.5260);
    uriMap.addVertex(12, "Chaffee", 41.4833, -71.5268);
    uriMap.addVertex(13, "CBLS", 41.4828, -71.5272);

    // measured walking times from times.txt (rounded to seconds)
    uriMap.addEdge(0, 1, 109);
    uriMap.addEdge(0, 2, 254);
    uriMap.addEdge(0, 3, 42);
    uriMap.addEdge(0, 4, 196);
    uriMap.addEdge(0, 5, 90);
    uriMap.addEdge(0, 6, 184);
    uriMap.addEdge(4, 5, 127);
    uriMap.addEdge(4, 6, 248);
    uriMap.addEdge(4, 3, 217);
    uriMap.addEdge(3, 5, 115);
    uriMap.addEdge(3, 2, 237);
    uriMap.addEdge(7, 4, 306);
    uriMap.addEdge(1, 8, 45);
    uriMap.addEdge(1, 12, 170);
    uriMap.addEdge(1, 11, 165);
    uriMap.addEdge(1, 6, 191);
    uriMap.addEdge(8, 6, 120);
    uriMap.addEdge(8, 9, 159);
    uriMap.addEdge(8, 10, 165);
    uriMap.addEdge(8, 11, 80);
    uriMap.addEdge(8, 12, 171);
    uriMap.addEdge(9, 10, 196);
    uriMap.addEdge(9, 11, 125);
    uriMap.addEdge(13, 12, 57);
    uriMap.addEdge(13, 11, 153);
    uriMap.addEdge(13, 1, 182);
    uriMap.addEdge(13, 8, 276);
    uriMap.addEdge(12, 11, 78);
    uriMap.addEdge(12, 6, 333);
    uriMap.addEdge(2, 12, 145);
    uriMap.addEdge(2, 1, 308);
    uriMap.addEdge(11, 10, 281);

    std::cout << "Rhoute Island - URI Campus\n";
    std::cout << uriMap.vertices.size() << " locations\n\n";

    // routes to test
    struct Query { int from; int to; };
    Query queries[] = {
        {0, 2},         // hope commons > white hall
        {7, 9},
        {0, 10},
        {13, 6},
        {7, 10},
        {4, 9},
        {5, 9},
        {11, 2},
    };
    int numQueries = sizeof(queries) / sizeof(queries[0]);

    // write csv for the R report
    std::ofstream csv("benchmark.csv");
    csv << "from,to,algorithm,walking_time_s,vertices_explored,queue_heap_ops,exec_time_us\n";

    for(int qi = 0; qi < numQueries; qi++){
        int src = queries[qi].from;
        int dst = queries[qi].to;
        std::string fromName = uriMap.vertices[src].location;
        std::string toName = uriMap.vertices[dst].location;

        std::cout << "------------------------------------\n";
        std::cout << fromName << " --> " << toName << "\n";
        std::cout << "------------------------------------\n";

        // BFS
        auto t0 = std::chrono::high_resolution_clock::now();
        BFSResult bfsRes = bfs(uriMap, src, dst);
        auto t1 = std::chrono::high_resolution_clock::now();
        long long bfsUs = std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();

        std::cout << "[BFS]\n";
        std::cout << "  Path: ";
        printPath(uriMap, bfsRes.path);
        std::cout << "  Walking time: " << bfsRes.totalTime << "s\n";
        std::cout << "  Explored: " << bfsRes.verticesExplored << " vertices\n";
        std::cout << "  Queue ops: " << bfsRes.queueOps << "\n";
        std::cout << "  Exec time: " << bfsUs << " us\n";

        csv << fromName << "," << toName << ",BFS,"
            << bfsRes.totalTime << "," << bfsRes.verticesExplored << ","
            << bfsRes.queueOps << "," << bfsUs << "\n";

        // Dijkstra
        t0 = std::chrono::high_resolution_clock::now();
        DijkstraResult dijRes = dijkstra(uriMap, src, dst);
        t1 = std::chrono::high_resolution_clock::now();
        long long dijUs = std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();

        std::cout << "[Dijkstra]\n";
        std::cout << "  Path: ";
        printPath(uriMap, dijRes.path);
        std::cout << "  Walking time: " << dijRes.totalTime << "s\n";
        std::cout << "  Explored: " << dijRes.verticesExplored << " vertices\n";
        std::cout << "  Heap ops: " << dijRes.heapOps << "\n";
        std::cout << "  Exec time: " << dijUs << " us\n";

        csv << fromName << "," << toName << ",Dijkstra,"
            << dijRes.totalTime << "," << dijRes.verticesExplored << ","
            << dijRes.heapOps << "," << dijUs << "\n";

        // A*
        t0 = std::chrono::high_resolution_clock::now();
        AStarResult aRes = aStar(uriMap, src, dst);
        t1 = std::chrono::high_resolution_clock::now();
        long long aUs = std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();

        std::cout << "[A*]\n";
        std::cout << "  Path: ";
        printPath(uriMap, aRes.path);
        std::cout << "  Walking time: " << aRes.totalTime << "s\n";
        std::cout << "  Explored: " << aRes.verticesExplored << " vertices\n";
        std::cout << "  Heap ops: " << aRes.heapOps << "\n";
        std::cout << "  Exec time: " << aUs << " us\n";

        csv << fromName << "," << toName << ",AStar,"
            << aRes.totalTime << "," << aRes.verticesExplored << ","
            << aRes.heapOps << "," << aUs << "\n";

        std::cout << "\n";
    }

    csv.close();
    std::cout << "Benchmark data saved to benchmark.csv\n";

    return 0;
}
