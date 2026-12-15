#pragma once
#include "Graph.hpp"

// Shared single-floor layout used by the application and floor tests.
// Source: EvacSim_corrected_adjacency_matrix.xlsx (Sheet1).
// Graph stores each undirected physical connection only once.
// Node names and types match the current main.cpp (some are provisional).

inline Graph buildFloorGraph() {
    Graph graph;

    // Rooms
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    graph.addNode(Node(2, "room-2", NodeType::ROOM));
    graph.addNode(Node(3, "room-3", NodeType::ROOM));
    graph.addNode(Node(4, "room-4", NodeType::ROOM));
    graph.addNode(Node(5, "room-5", NodeType::ROOM));
    graph.addNode(Node(6, "room-6", NodeType::ROOM));
    graph.addNode(Node(7, "room-7", NodeType::ROOM));
    graph.addNode(Node(8, "room-8", NodeType::ROOM));

    // Doors
    graph.addNode(Node(101, "door", NodeType::DOOR));
    graph.addNode(Node(102, "door-102", NodeType::DOOR));
    graph.addNode(Node(103, "door-103", NodeType::DOOR));
    graph.addNode(Node(104, "door-104", NodeType::DOOR));
    graph.addNode(Node(105, "door-105", NodeType::DOOR));
    graph.addNode(Node(106, "door-106", NodeType::DOOR));
    graph.addNode(Node(107, "door-107", NodeType::DOOR));
    graph.addNode(Node(114, "door-114", NodeType::DOOR));
    graph.addNode(Node(117, "door-117", NodeType::DOOR));

    // Junctions
    graph.addNode(Node(201, "lobby-hall", NodeType::JUNCTION));
    graph.addNode(Node(202, "north-hall-1", NodeType::JUNCTION));
    graph.addNode(Node(203, "north-hall-2", NodeType::JUNCTION));
    graph.addNode(Node(204, "junction-204", NodeType::JUNCTION));
    graph.addNode(Node(205, "junction-205", NodeType::JUNCTION));
    graph.addNode(Node(206, "junction-206", NodeType::JUNCTION));
    graph.addNode(Node(207, "junction-207", NodeType::JUNCTION));

    // Exits
    graph.addNode(Node(401, "main-entrance-and-exit", NodeType::EXIT));
    graph.addNode(Node(402, "exit-402", NodeType::EXIT));
    graph.addNode(Node(403, "exit-403", NodeType::EXIT));

    // Room-to-door connections
    graph.addEdge(Edge(1, 1, 101, 1.5));
    graph.addEdge(Edge(2, 2, 102, 1.5));
    graph.addEdge(Edge(3, 3, 103, 1.5));
    graph.addEdge(Edge(4, 4, 104, 2.0));
    graph.addEdge(Edge(5, 4, 114, 2.0));
    graph.addEdge(Edge(6, 5, 105, 1.0));
    graph.addEdge(Edge(7, 6, 106, 1.5));
    graph.addEdge(Edge(8, 7, 107, 2.5));
    graph.addEdge(Edge(9, 7, 117, 3.5));

    // Door-to-junction connections
    graph.addEdge(Edge(101, 101, 202, 6.0));
    graph.addEdge(Edge(102, 102, 203, 1.0));
    graph.addEdge(Edge(103, 103, 203, 1.0));
    graph.addEdge(Edge(104, 103, 204, 1.5));
    graph.addEdge(Edge(105, 103, 205, 1.5));
    graph.addEdge(Edge(106, 104, 205, 1.0));
    graph.addEdge(Edge(107, 105, 206, 4.5));
    graph.addEdge(Edge(108, 106, 204, 2.0));
    graph.addEdge(Edge(109, 106, 207, 2.5));
    graph.addEdge(Edge(110, 107, 204, 2.0));
    graph.addEdge(Edge(111, 107, 205, 5.0));

    // Junction-to-junction connections
    graph.addEdge(Edge(201, 202, 203, 1.0));
    graph.addEdge(Edge(202, 203, 201, 2.0));
    graph.addEdge(Edge(203, 203, 204, 6.0));
    graph.addEdge(Edge(204, 204, 205, 4.0));
    graph.addEdge(Edge(205, 205, 206, 3.5));

    // Door-to-exit connections
    graph.addEdge(Edge(301, 105, 403, 6.0));
    graph.addEdge(Edge(302, 114, 403, 2.0));
    graph.addEdge(Edge(303, 117, 402, 1.5));

    // Junction-to-exit connections
    graph.addEdge(Edge(401, 201, 401, 1.5));
    graph.addEdge(Edge(402, 205, 402, 7.5));
    graph.addEdge(Edge(403, 207, 403, 3.0));

    // Direct room-to-junction connection (there is no door between 8 and 201)
    graph.addEdge(Edge(501, 8, 201, 3.0));

    return graph;
}
