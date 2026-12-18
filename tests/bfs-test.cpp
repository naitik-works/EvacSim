#include "../src/BFS.hpp"
#include "../src/FloorGraph.hpp"

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

#ifdef NDEBUG
#error "BFS tests require assertions. Compile without -DNDEBUG."
#endif

// A small graph with two reachable exits and one disconnected exit.
Graph buildTestGraph() {
    Graph graph;
    graph.addNode(Node(1, "start", NodeType::ROOM));
    graph.addNode(Node(2, "junction", NodeType::JUNCTION));
    graph.addNode(Node(3, "room", NodeType::ROOM));
    graph.addNode(Node(401, "exit-401", NodeType::EXIT));
    graph.addNode(Node(402, "exit-402", NodeType::EXIT));
    graph.addNode(Node(403, "isolated-exit", NodeType::EXIT));

    graph.addEdge(Edge(1, 1, 2, 2.0));
    graph.addEdge(Edge(2, 2, 3, 1.0));
    graph.addEdge(Edge(3, 3, 1, 1.0)); // Cycle
    graph.addEdge(Edge(4, 2, 401, 3.0));
    graph.addEdge(Edge(5, 3, 402, 4.0));
    return graph;
}

void testReachableExits() {
    const Graph graph = buildTestGraph();
    assert((findReachableExits(graph, 1) == std::vector<int>{401, 402}));
    std::cout << "testReachableExits: PASSED\n";
}

void testDisconnectedExitExcluded() {
    const Graph graph = buildTestGraph();
    const auto exits = findReachableExits(graph, 1);
    assert((exits == std::vector<int>{401, 402}));
    std::cout << "testDisconnectedExitExcluded: PASSED\n";
}

void testStartAtExit() {
    const Graph graph = buildTestGraph();
    assert((findReachableExits(graph, 403) == std::vector<int>{403}));
    std::cout << "testStartAtExit: PASSED\n";
}

void testNoReachableExit() {
    Graph graph;
    graph.addNode(Node(1, "room", NodeType::ROOM));
    graph.addNode(Node(2, "junction", NodeType::JUNCTION));
    graph.addNode(Node(401, "exit", NodeType::EXIT));
    graph.addEdge(Edge(1, 1, 2, 1.0));

    assert(findReachableExits(graph, 1).empty());
    std::cout << "testNoReachableExit: PASSED\n";
}

void testInvalidStartNode() {
    const Graph graph = buildTestGraph();
    bool threw = false;
    try {
        (void)findReachableExits(graph, 999);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);
    std::cout << "testInvalidStartNode: PASSED\n";
}

void testCycleDoesNotDuplicateExits() {
    const Graph graph = buildTestGraph();
    assert((findReachableExits(graph, 3) == std::vector<int>{401, 402}));
    std::cout << "testCycleDoesNotDuplicateExits: PASSED\n";
}

void testActualFloor() {
    const Graph graph = buildFloorGraph();
    const std::vector<int> expected = {401, 402, 403};
    for (int roomId : {1, 4, 6, 8}) {
        assert(findReachableExits(graph, roomId) == expected);
    }
    std::cout << "testActualFloor: PASSED\n";
}

int main() {
    std::cout << "===== EVACSIM BFS TESTS =====\n\n";
    testReachableExits();
    testDisconnectedExitExcluded();
    testStartAtExit();
    testNoReachableExit();
    testInvalidStartNode();
    testCycleDoesNotDuplicateExits();
    testActualFloor();
    std::cout << "\nAll 7 BFS tests passed successfully.\n";
    return 0;
}
