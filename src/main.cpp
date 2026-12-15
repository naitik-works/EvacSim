#include "Graph.hpp"
#include "FloorGraph.hpp"
#include <algorithm>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <vector>



int main() {
   try
{Graph buildingGraph=buildFloorGraph();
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

        return EXIT_SUCCESS;
    } catch (const std::exception& error) {
        std::cerr << "Failed to construct the floor graph: "
                  << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
