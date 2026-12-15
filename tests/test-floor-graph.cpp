#include "../src/Graph.hpp"
#include "../src/FloorGraph.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <stdexcept>
#include <vector>

#ifdef NDEBUG
#error "Floor tests require assertions. Compile without -DNDEBUG."
#endif

// Source: EvacSim_corrected_adjacency_matrix.xlsx (Sheet1).
// A blank matrix cell means no connection. Diagonal zeros are not edges.
// Each connection below appears only once because the graph is undirected.

struct Connection {
    int from;
    int to;
    double distance;
};

const std::vector<int> floorNodeIds = {
    1, 2, 3, 4, 5, 6, 7, 8,
    101, 102, 103, 104, 105, 106, 107, 114, 117,
    201, 202, 203, 204, 205, 206, 207,
    401, 402, 403
};

const std::vector<Connection> expectedConnections = {
    {1, 101, 1.5},   {2, 102, 1.5},   {3, 103, 1.5},
    {4, 104, 2.0},   {4, 114, 2.0},   {5, 105, 1.0},
    {6, 106, 1.5},   {7, 107, 2.5},   {7, 117, 3.5},
    {8, 201, 3.0},   {101, 202, 6.0}, {102, 203, 1.0},
    {103, 203, 1.0}, {103, 204, 1.5}, {103, 205, 1.5},
    {104, 205, 1.0}, {105, 206, 4.5}, {105, 403, 6.0},
    {106, 204, 2.0}, {106, 207, 2.5}, {107, 204, 2.0},
    {107, 205, 5.0}, {114, 403, 2.0}, {117, 402, 1.5},
    {201, 203, 2.0}, {201, 401, 1.5}, {202, 203, 1.0},
    {203, 204, 6.0}, {204, 205, 4.0}, {205, 206, 3.5},
    {205, 402, 7.5}, {207, 403, 3.0}
};

// Build the same floor currently constructed in src/main.cpp.
// Names and node types come from main.cpp; the spreadsheet supplies IDs and distances.
// A future shared floor-building function would let main.cpp and this test use one builder.
Graph graph=buildFloorGraph();

// Find the stored distance for one connection.
double getDistanceBetween(const Graph& graph, int from, int to) {
    for (int edgeId : graph.getIncidentEdges(from)) {
        const Edge& edge = graph.getEdge(edgeId);
        if (edge.getOtherNodeId(from) == to) {
            return edge.getDistance();
        }
    }
    throw std::logic_error("Connection not found in floor graph.");
}

void testNodeCount(const Graph& graph) {
    assert(graph.getNodeCount() == 27);
    for (int nodeId : floorNodeIds) {
        assert(graph.hasNode(nodeId));
    }
    std::cout << "testNodeCount: PASSED\n";
}

void testNodeTypes(const Graph& graph) {
    for (int id = 1; id <= 8; ++id) {
        assert(graph.getNode(id).getType() == NodeType::ROOM);
    }
    for (int id : {101, 102, 103, 104, 105, 106, 107, 114, 117}) {
        assert(graph.getNode(id).getType() == NodeType::DOOR);
    }
    for (int id : {201, 202, 203, 204, 205, 206, 207}) {
        assert(graph.getNode(id).getType() == NodeType::JUNCTION);
    }
    for (int id : {401, 402, 403}) {
        assert(graph.getNode(id).getType() == NodeType::EXIT);
    }
    std::cout << "testNodeTypes: PASSED\n";
}

void testEdgeCount(const Graph& graph) {
    assert(expectedConnections.size() == 32);
    assert(graph.getEdgeCount() == expectedConnections.size());
    std::cout << "testEdgeCount: PASSED\n";
}

void testExits(const Graph& graph) {
    std::vector<int> exits = graph.getExits();
    std::sort(exits.begin(), exits.end());
    const std::vector<int> expected = {401, 402,403};
    assert(exits == expected);
    std::cout << "testExits: PASSED\n";
}

// Verify all 32 nonempty connections in the Excel adjacency matrix.
void testExpectedConnections(const Graph& graph) {
    for (const Connection& connection : expectedConnections) {
        assert(graph.edgeExists(connection.from, connection.to));
        assert(graph.edgeExists(connection.to, connection.from));

        const double actualDistance = getDistanceBetween(
            graph, connection.from, connection.to
        );
        assert(std::abs(actualDistance - connection.distance) < 0.000001);
    }
    std::cout << "testExpectedConnections: PASSED\n";
}

// Verify blank cells mean no edge and diagonal zeros mean no self-loop.
void testNoUnexpectedConnections(const Graph& graph) {
    for (std::size_t i = 0; i < floorNodeIds.size(); ++i) {
        const int from = floorNodeIds[i];
        assert(!graph.edgeExists(from, from));

        for (std::size_t j = i + 1; j < floorNodeIds.size(); ++j) {
            const int to = floorNodeIds[j];
            bool expected = false;

            for (const Connection& connection : expectedConnections) {
                if ((connection.from == from && connection.to == to) ||
                    (connection.from == to && connection.to == from)) {
                    expected = true;
                    break;
                }
            }

            assert(graph.edgeExists(from, to) == expected);
            assert(graph.edgeExists(to, from) == expected);
        }
    }
    std::cout << "testNoUnexpectedConnections: PASSED\n";
}

void testNeighborsAndDegrees(const Graph& graph) {
    for (int nodeId : floorNodeIds) {
        std::vector<int> expectedNeighbors;

        for (const Connection& connection : expectedConnections) {
            if (connection.from == nodeId) {
                expectedNeighbors.push_back(connection.to);
            } else if (connection.to == nodeId) {
                expectedNeighbors.push_back(connection.from);
            }
        }

        std::vector<int> actualNeighbors = graph.getNeighbors(nodeId);
        std::sort(expectedNeighbors.begin(), expectedNeighbors.end());
        std::sort(actualNeighbors.begin(), actualNeighbors.end());

        assert(actualNeighbors == expectedNeighbors);
        assert(graph.getIncidentEdges(nodeId).size() == expectedNeighbors.size());
    }
    std::cout << "testNeighborsAndDegrees: PASSED\n";
}

// Each undirected edge is stored once and listed at both endpoints.
void testEdgeRegistration(const Graph& graph) {
    std::map<int, int> occurrences;

    for (int nodeId : floorNodeIds) {
        for (int edgeId : graph.getIncidentEdges(nodeId)) {
            const Edge& edge = graph.getEdge(edgeId);
            assert(edge.getSourceId() == nodeId || edge.getDestinationId() == nodeId);
            ++occurrences[edgeId];
        }
    }

    assert(occurrences.size() == graph.getEdgeCount());
    for (const auto& entry : occurrences) {
        assert(entry.second == 2);
    }
    std::cout << "testEdgeRegistration: PASSED\n";
}

// Explicitly check the corrected and unusual links in the floor plan.
void testSpecialConnections(const Graph& graph) {
    assert(graph.edgeExists(4, 114));
    assert(getDistanceBetween(graph, 4, 114) == 2.0);
    assert(graph.edgeExists(7, 117));
    assert(getDistanceBetween(graph, 7, 117) == 3.5);
    assert(graph.edgeExists(8, 201));
    assert(getDistanceBetween(graph, 8, 201) == 3.0);
    std::cout << "testSpecialConnections: PASSED\n";
}

// Start at exit 401 and check that every floor node is reachable.
// This is a connectivity check, not an evacuation simulation.
void testFloorConnectivity(const Graph& graph) {
    std::queue<int> toVisit;
    std::set<int> visited;

    toVisit.push(401);
    visited.insert(401);

    while (!toVisit.empty()) {
        const int current = toVisit.front();
        toVisit.pop();

        for (int neighbor : graph.getNeighbors(current)) {
            if (visited.insert(neighbor).second) {
                toVisit.push(neighbor);
            }
        }
    }

    assert(visited.size() == graph.getNodeCount());
    std::cout << "testFloorConnectivity: PASSED\n";
}

int main() {
    std::cout << "===== EVACSIM FLOOR GRAPH TESTS =====\n\n";

    const Graph graph = buildFloorGraph();

    testNodeCount(graph);
    testNodeTypes(graph);
    testEdgeCount(graph);
    testExits(graph);
    testExpectedConnections(graph);
    testNoUnexpectedConnections(graph);
    testNeighborsAndDegrees(graph);
    testEdgeRegistration(graph);
    testSpecialConnections(graph);
    testFloorConnectivity(graph);

    std::cout << "\nAll 10 Floor Graph tests passed successfully.\n";
    return 0;
}
