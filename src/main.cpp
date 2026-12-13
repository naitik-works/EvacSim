#include "Graph.hpp"

#include <algorithm>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <vector>

// Source: EvacSim_corrected_adjacency_matrix.xlsx, Sheet1.
// This is a compiled snapshot, not a runtime Excel importer.
// Blank cells mean NO connection; diagonal zeros are NOT self-edges.
//
// Confirmed corrections: 114 -> 4 = 2.0 and 117 -> 7 = 3.5.
// Both connections are undirected and stored once.
// The original workbook is unchanged.
//
// Only the six practice-node names were supplied. Other names are neutral
// placeholders, and their types follow the provisional ID-group convention:
//   1-8 ROOM; 101-107,114,117 DOOR; 201-207 JUNCTION; 401-403 EXIT.
// In particular, node 8 is provisionally a ROOM with a direct junction link.
// Requires the NodeType::DOOR enum and display case from the working sample.

int main() {
    try {
        Graph buildingGraph;

        // Add every matrix node BEFORE adding any edges.

        // ROOM nodes.
        buildingGraph.addNode(Node(1, "cabin-1", NodeType::ROOM));
        buildingGraph.addNode(Node(2, "room-2", NodeType::ROOM));
        buildingGraph.addNode(Node(3, "room-3", NodeType::ROOM));
        buildingGraph.addNode(Node(4, "room-4", NodeType::ROOM));
        buildingGraph.addNode(Node(5, "room-5", NodeType::ROOM));
        buildingGraph.addNode(Node(6, "room-6", NodeType::ROOM));
        buildingGraph.addNode(Node(7, "room-7", NodeType::ROOM));
        buildingGraph.addNode(Node(8, "room-8", NodeType::ROOM));

        // DOOR nodes.
        buildingGraph.addNode(Node(101, "door", NodeType::DOOR));
        buildingGraph.addNode(Node(102, "door-102", NodeType::DOOR));
        buildingGraph.addNode(Node(103, "door-103", NodeType::DOOR));
        buildingGraph.addNode(Node(104, "door-104", NodeType::DOOR));
        buildingGraph.addNode(Node(105, "door-105", NodeType::DOOR));
        buildingGraph.addNode(Node(106, "door-106", NodeType::DOOR));
        buildingGraph.addNode(Node(107, "door-107", NodeType::DOOR));
        buildingGraph.addNode(Node(114, "door-114", NodeType::DOOR));
        buildingGraph.addNode(Node(117, "door-117", NodeType::DOOR));

        // JUNCTION nodes.
        buildingGraph.addNode(Node(201, "lobby-hall", NodeType::JUNCTION));
        buildingGraph.addNode(Node(202, "north-hall-1", NodeType::JUNCTION));
        buildingGraph.addNode(Node(203, "north-hall-2", NodeType::JUNCTION));
        buildingGraph.addNode(Node(204, "junction-204", NodeType::JUNCTION));
        buildingGraph.addNode(Node(205, "junction-205", NodeType::JUNCTION));
        buildingGraph.addNode(Node(206, "junction-206", NodeType::JUNCTION));
        buildingGraph.addNode(Node(207, "junction-207", NodeType::JUNCTION));

        // EXIT nodes.
        buildingGraph.addNode(Node(401, "main-entrance-and-exit", NodeType::EXIT));
        buildingGraph.addNode(Node(402, "exit-402", NodeType::EXIT));
        buildingGraph.addNode(Node(403, "exit-403", NodeType::EXIT));

        // Edge(edgeId, sourceNodeId, destinationNodeId, distance).
        // Each physical connection is stored ONCE; Graph adds both directions.

        // Room <-> door; IDs 1-100.
        buildingGraph.addEdge(Edge(1, 1, 101, 1.5));
        buildingGraph.addEdge(Edge(2, 2, 102, 1.5));
        buildingGraph.addEdge(Edge(3, 3, 103, 1.5));
        buildingGraph.addEdge(Edge(4, 4, 104, 2.0));
        // Confirmed bidirectional connection.
        buildingGraph.addEdge(Edge(5, 4, 114, 2.0));
        buildingGraph.addEdge(Edge(6, 5, 105, 1.0));
        buildingGraph.addEdge(Edge(7, 6, 106, 1.5));
        buildingGraph.addEdge(Edge(8, 7, 107, 2.5));
        // Confirmed bidirectional connection.
        buildingGraph.addEdge(Edge(9, 7, 117, 3.5));

        // Door <-> junction; IDs 101-200.
        buildingGraph.addEdge(Edge(101, 101, 202, 6.0));
        buildingGraph.addEdge(Edge(102, 102, 203, 1.0));
        buildingGraph.addEdge(Edge(103, 103, 203, 1.0));
        buildingGraph.addEdge(Edge(104, 103, 204, 1.5));
        buildingGraph.addEdge(Edge(105, 103, 205, 1.5));
        buildingGraph.addEdge(Edge(106, 104, 205, 1.0));
        buildingGraph.addEdge(Edge(107, 105, 206, 4.5));
        buildingGraph.addEdge(Edge(108, 106, 204, 2.0));
        buildingGraph.addEdge(Edge(109, 106, 207, 2.5));
        buildingGraph.addEdge(Edge(110, 107, 204, 2.0));
        buildingGraph.addEdge(Edge(111, 107, 205, 5.0));

        // Junction <-> junction; IDs 201-300.
        buildingGraph.addEdge(Edge(201, 202, 203, 1.0));
        buildingGraph.addEdge(Edge(202, 203, 201, 2.0));
        buildingGraph.addEdge(Edge(203, 203, 204, 6.0));
        buildingGraph.addEdge(Edge(204, 204, 205, 4.0));
        buildingGraph.addEdge(Edge(205, 205, 206, 3.5));

        // Door <-> exit; IDs 301-400.
        buildingGraph.addEdge(Edge(301, 105, 403, 6.0));
        buildingGraph.addEdge(Edge(302, 114, 403, 2.0));
        buildingGraph.addEdge(Edge(303, 117, 402, 1.5));

        // Junction <-> exit; IDs 401-500.
        buildingGraph.addEdge(Edge(401, 201, 401, 1.5));
        buildingGraph.addEdge(Edge(402, 205, 402, 7.5));
        buildingGraph.addEdge(Edge(403, 207, 403, 3.0));

        // Room <-> junction; provisional new range 501-600.
        // Preserve this direct link; do not invent an intermediate door.
        buildingGraph.addEdge(Edge(501, 8, 201, 3.0));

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
