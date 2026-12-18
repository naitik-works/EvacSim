#include "../src/BFS.hpp"
#include "../src/Dijkstra.hpp"
#include "../src/FloorGraph.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <vector>

#ifdef NDEBUG
#error "Dijkstra tests require assertions. Compile without -DNDEBUG."
#endif

// The two-edge route to 401 is longer than the three-edge route to 402.
Graph buildTestGraph() {
    Graph graph;
    graph.addNode(Node(1, "start", NodeType::ROOM));
    graph.addNode(Node(2, "junction-2", NodeType::JUNCTION));
    graph.addNode(Node(3, "junction-3", NodeType::JUNCTION));
    graph.addNode(Node(401, "exit-401", NodeType::EXIT));
    graph.addNode(Node(402, "exit-402", NodeType::EXIT));
    graph.addNode(Node(403, "isolated-exit", NodeType::EXIT));

    graph.addEdge(Edge(1, 1, 401, 10.0));
    graph.addEdge(Edge(2, 1, 2, 2.0));
    graph.addEdge(Edge(3, 2, 3, 1.0));
    graph.addEdge(Edge(4, 3, 402, 2.0));
    return graph;
}

void testShortestWeightedPath() {
    const Graph graph = buildTestGraph();
    const auto result = findShortestExitPath(graph, 1, {401, 402});

    assert(result.found);
    assert(result.exitId == 402);
    assert(std::abs(result.totalDistance - 5.0) < 0.000001);
    assert((result.path == std::vector<int>{1, 2, 3, 402}));
    std::cout << "testShortestWeightedPath: PASSED\n";
}

void testOnlySpecifiedExitConsidered() {
    const Graph graph = buildTestGraph();
    const auto result = findShortestExitPath(graph, 1, {401});

    assert(result.found);
    assert(result.exitId == 401);
    assert(std::abs(result.totalDistance - 10.0) < 0.000001);
    assert((result.path == std::vector<int>{1, 401}));
    std::cout << "testOnlySpecifiedExitConsidered: PASSED\n";
}

void testUnreachableExit() {
    const Graph graph = buildTestGraph();
    const auto result = findShortestExitPath(graph, 1, {403});

    assert(!result.found);
    assert(result.path.empty());
    std::cout << "testUnreachableExit: PASSED\n";
}

void testEmptyExitList() {
    const Graph graph = buildTestGraph();
    const auto result = findShortestExitPath(graph, 1, {});

    assert(!result.found);
    assert(result.path.empty());
    std::cout << "testEmptyExitList: PASSED\n";
}

void testStartingAtExit() {
    const Graph graph = buildTestGraph();
    const auto result = findShortestExitPath(graph, 403, {403});

    assert(result.found);
    assert(result.exitId == 403);
    assert(result.totalDistance == 0.0);
    assert((result.path == std::vector<int>{403}));
    std::cout << "testStartingAtExit: PASSED\n";
}

void testInvalidStartNode() {
    const Graph graph = buildTestGraph();
    bool threw = false;
    try {
        (void)findShortestExitPath(graph, 999, {401});
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);
    std::cout << "testInvalidStartNode: PASSED\n";
}

void testInvalidExitId() {
    const Graph graph = buildTestGraph();
    bool threw = false;
    try {
        (void)findShortestExitPath(graph, 1, {2}); // Node 2 is not an exit.
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);
    std::cout << "testInvalidExitId: PASSED\n";
}

void testActualFloorWithBFS() {
    const Graph graph = buildFloorGraph();
    const auto exits = findReachableExits(graph, 4);
    assert((exits == std::vector<int>{401, 402, 403}));

    const auto result = findShortestExitPath(graph, 4, exits);
    assert(result.found);
    assert(result.exitId == 403);
    assert(std::abs(result.totalDistance - 4.0) < 0.000001);
    assert((result.path == std::vector<int>{4, 114, 403}));
    std::cout << "testActualFloorWithBFS: PASSED\n";
}

int main() {
    std::cout << "===== EVACSIM DIJKSTRA TESTS =====\n\n";
    testShortestWeightedPath();
    testOnlySpecifiedExitConsidered();
    testUnreachableExit();
    testEmptyExitList();
    testStartingAtExit();
    testInvalidStartNode();
    testInvalidExitId();
    testActualFloorWithBFS();
    std::cout << "\nAll 8 Dijkstra tests passed successfully.\n";
    return 0;
}
