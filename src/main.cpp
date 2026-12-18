#include "Graph.hpp"
#include "FloorGraph.hpp"
#include "Bfs.hpp"
#include "Dijkstra.hpp"

#include <algorithm>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <vector>



int main() {
   try
     { Graph buildingGraph=buildFloorGraph();
        // Basic construction checks.
        auto exitIds = buildingGraph.getExits();
        std::sort(exitIds.begin(), exitIds.end());

            if (buildingGraph.getNodeCount() != 27 ||
            buildingGraph.getEdgeCount() != 32 ||
            exitIds != std::vector<int>{401, 402, 403}) {
            throw std::logic_error("Unexpected floor node, edge, or exit data.");
             }

             buildingGraph.displayGraph();
             std::cout << "Total Exits : " << exitIds.size() << '\n';
        std::cout << "Exit IDs    : 401, 402, 403\n";
        std::cout << "Status      : FLOOR GRAPH CONSTRUCTED\n";
        std::cout << "This displays adjacency, not an automatically found route.\n";
       

// Starting position
int startNodeId = 6;

// Find reachable exits using BFS.
std::vector<int> reachableExits =
    findReachableExits(buildingGraph, startNodeId);

// Find the shortest path using Dijkstra.
DijkstraResult result =
    findShortestExitPath(buildingGraph, startNodeId, reachableExits);

// Display the result.
std::cout << "\n===== DIJKSTRA RESULTS =====\n";

if (result.found) {
    std::cout << "Starting Node: " << startNodeId << '\n';
    std::cout << "Nearest Exit: " << result.exitId << '\n';
    std::cout << "Total Distance: " << result.totalDistance << " metres\n";

    std::cout << "Shortest Path: ";

    for (std::size_t i = 0; i < result.path.size(); ++i) {
        std::cout << result.path[i];

        if (i + 1 < result.path.size()) {
            std::cout << " -> ";
        }
    }

    std::cout << '\n';
} else {
    std::cout << "No evacuation path found.\n";
}


        return EXIT_SUCCESS;
        } catch (const std::exception& error) {
        std::cerr << "Failed to construct the floor graph: "
                  << error.what() << '\n';
                  
        return EXIT_FAILURE;
            
       }
 

}
