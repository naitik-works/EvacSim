#include "../src/Graph.hpp"
#include <cassert>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>
#include <limits>
#include <sstream>
#include <string>

void testEmptyGraph() {
    Graph graph;

    assert(graph.getNodeCount() == 0);
    assert(graph.getEdgeCount() == 0);
    assert(!graph.hasNode(1));
    assert(!graph.hasEdge(1));
    assert(graph.getExits().empty());

    std::cout << "testEmptyGraph: PASSED\n";
}

void testAddNode() {
Graph graph;
    graph.addNode(Node(1,"cabin-1",NodeType::ROOM));
    assert(graph.hasNode(1));
    assert(graph.getNodeCount()==1);
    assert(graph.getEdgeCount()==0);
    assert(graph.getNeighbors(1).empty());

    std::cout << "testAddNode: PASSED\n";
}
void testDuplicateNode(){
    Graph graph;
    
    graph.addNode(Node(1,"cabin-1",NodeType::ROOM));
    bool exceptionThrown= false;
    try {
        graph.addNode(Node(1,"reception",NodeType::ROOM));
    }
     catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }
  assert(exceptionThrown);
  assert(graph.getNodeCount() == 1);
  assert(graph.hasNode(1));
  assert(graph.getNode(1).getName() == "cabin-1");
  assert(graph.getEdgeCount() == 0);
  assert(graph.getNeighbors(1).empty());


  std::cout << "testDuplicateNode: PASSED\n";

}

void testMultipleNodes(){
    Graph graph;
    graph.addNode(Node(1,"cabin-1",NodeType::ROOM));
    graph.addNode(Node(101,"cabin-1'sDoor",NodeType::DOOR));
    graph.addNode(Node(201,"lobby-hall",NodeType::JUNCTION));
    graph.addNode(Node(401,"main-exit-entrance",NodeType::EXIT));

    assert(graph.hasNode(1));
    assert(graph.hasNode(101));
    assert(graph.hasNode(201));
    assert(graph.hasNode(401));

    assert(graph.getNodeCount()==4);
    assert(graph.getEdgeCount()==0);

    assert(graph.getNeighbors(1).empty());
    assert(graph.getNeighbors(101).empty());
    assert(graph.getNeighbors(201).empty());    
    assert(graph.getNeighbors(401).empty());

    assert(graph.getNode(1).getName() == "cabin-1");
    assert(graph.getNode(101).getName() == "cabin-1'sDoor");
    assert(graph.getNode(201).getName() == "lobby-hall");
    assert(graph.getNode(401).getName() == "main-exit-entrance");


    std::cout << "testMultipleNodes: PASSED\n";
}

void testGetNode() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));

    const Node& node = graph.getNode(1);

    assert(node.getId() == 1);
    assert(node.getName() == "cabin-1");
    assert(node.getType() == NodeType::ROOM);

    std::cout << "testGetNode: PASSED\n";
}

void testGetInvalidNode() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    bool exceptionThrown = false;

    try {
        graph.getNode(999);
    }
    catch (const std::out_of_range&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);
    assert(graph.getNodeCount() == 1);
    assert(graph.hasNode(1));
    assert(!graph.hasNode(999));

    std::cout << "testGetInvalidNode: PASSED\n";
}

void testAddEdge() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    graph.addNode(Node(101, "door", NodeType::DOOR));

    graph.addEdge(Edge(501, 1, 101, 1.5));

    assert(graph.hasEdge(501));
    assert(graph.getNodeCount() == 2);
    assert(graph.getEdgeCount() == 1);
    assert(graph.edgeExists(1, 101));
    assert(graph.edgeExists(101, 1));
    assert(graph.getIncidentEdges(1) == std::vector<int>{501});
    assert(graph.getIncidentEdges(101) == std::vector<int>{501});

    std::cout << "testAddEdge: PASSED\n";
}

void testAddMultipleEdges() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    graph.addNode(Node(101, "door", NodeType::DOOR));
    graph.addNode(Node(201, "lobby-hall", NodeType::JUNCTION));
    graph.addNode(Node(401, "main-exit", NodeType::EXIT));

    graph.addEdge(Edge(501, 1, 101, 1.5));
    graph.addEdge(Edge(502, 101, 201, 4.0));
    graph.addEdge(Edge(503, 201, 401, 2.0));

    assert(graph.getNodeCount() == 4);
    assert(graph.getEdgeCount() == 3);
    assert(graph.hasEdge(501));
    assert(graph.hasEdge(502));
    assert(graph.hasEdge(503));
    assert(graph.edgeExists(1, 101));
    assert(graph.edgeExists(101, 201));
    assert(graph.edgeExists(201, 401));
    assert(!graph.edgeExists(1, 401));
    assert(std::abs(graph.getEdge(501).getDistance() - 1.5) < 1e-9);
    assert(std::abs(graph.getEdge(502).getDistance() - 4.0) < 1e-9);
    assert(std::abs(graph.getEdge(503).getDistance() - 2.0) < 1e-9);

    std::cout << "testAddMultipleEdges: PASSED\n";
}

void testGetEdge() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    graph.addNode(Node(101, "door", NodeType::DOOR));
    graph.addEdge(Edge(501, 1, 101, 1.5));

    const Edge& edge = graph.getEdge(501);

    assert(edge.getId() == 501);
    assert(edge.getSourceId() == 1);
    assert(edge.getDestinationId() == 101);
    assert(std::abs(edge.getDistance() - 1.5) < 1e-9);

    std::cout << "testGetEdge: PASSED\n";
}

void testGetInvalidEdge() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    graph.addNode(Node(101, "door", NodeType::DOOR));
    graph.addEdge(Edge(501, 1, 101, 1.5));
    bool exceptionThrown = false;

    try {
        graph.getEdge(999);
    }
    catch (const std::out_of_range&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);
    assert(graph.getEdgeCount() == 1);
    assert(graph.hasEdge(501));
    assert(!graph.hasEdge(999));

    std::cout << "testGetInvalidEdge: PASSED\n";
}

void testDuplicateEdgeId() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    graph.addNode(Node(101, "door", NodeType::DOOR));
    graph.addNode(Node(201, "lobby-hall", NodeType::JUNCTION));
    graph.addEdge(Edge(501, 1, 101, 1.5));
    bool exceptionThrown = false;

    try {
        graph.addEdge(Edge(501, 101, 201, 2.0));
    }
    catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);
    assert(graph.getNodeCount() == 3);
    assert(graph.getEdgeCount() == 1);
    assert(graph.getEdge(501).getSourceId() == 1);
    assert(graph.getEdge(501).getDestinationId() == 101);
    assert(std::abs(graph.getEdge(501).getDistance() - 1.5) < 1e-9);
    assert(graph.getIncidentEdges(1) == std::vector<int>{501});
    assert(graph.getIncidentEdges(101) == std::vector<int>{501});
    assert(graph.getIncidentEdges(201).empty());
    assert(graph.getNeighbors(1) == std::vector<int>{101});
    assert(graph.getNeighbors(101) == std::vector<int>{1});
    assert(graph.getNeighbors(201).empty());

    std::cout << "testDuplicateEdgeId: PASSED\n";
}

void testMissingSourceNode() {
    Graph graph;
    graph.addNode(Node(101, "door", NodeType::DOOR));
    bool exceptionThrown = false;

    try {
        graph.addEdge(Edge(501, 999, 101, 1.5));
    }
    catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);
    assert(graph.getNodeCount() == 1);
    assert(graph.getEdgeCount() == 0);
    assert(!graph.hasNode(999));
    assert(!graph.hasEdge(501));
    assert(graph.getNode(101).getName() == "door");
    assert(graph.getIncidentEdges(101).empty());
    assert(graph.getNeighbors(101).empty());

    std::cout << "testMissingSourceNode: PASSED\n";
}

void testMissingDestinationNode() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    bool exceptionThrown = false;

    try {
        graph.addEdge(Edge(501, 1, 999, 1.5));
    }
    catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);
    assert(graph.getNodeCount() == 1);
    assert(graph.getEdgeCount() == 0);
    assert(!graph.hasNode(999));
    assert(!graph.hasEdge(501));
    assert(graph.getNode(1).getName() == "cabin-1");
    assert(graph.getIncidentEdges(1).empty());
    assert(graph.getNeighbors(1).empty());

    std::cout << "testMissingDestinationNode: PASSED\n";
}

void testSelfLoop() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    bool exceptionThrown = false;

    try {
        graph.addEdge(Edge(501, 1, 1, 1.5));
    }
    catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);
    assert(graph.getNodeCount() == 1);
    assert(graph.getEdgeCount() == 0);
    assert(!graph.hasEdge(501));
    assert(!graph.edgeExists(1, 1));
    assert(graph.getNode(1).getName() == "cabin-1");
    assert(graph.getIncidentEdges(1).empty());
    assert(graph.getNeighbors(1).empty());

    std::cout << "testSelfLoop: PASSED\n";
}

void testZeroDistance() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    graph.addNode(Node(101, "door", NodeType::DOOR));
    bool exceptionThrown = false;

    try {
        graph.addEdge(Edge(501, 1, 101, 0.0));
    }
    catch (const std::out_of_range&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);
    assert(graph.getNodeCount() == 2);
    assert(graph.getEdgeCount() == 0);
    assert(!graph.hasEdge(501));
    assert(graph.getNode(1).getName() == "cabin-1");
    assert(graph.getNode(101).getName() == "door");
    assert(graph.getIncidentEdges(1).empty());
    assert(graph.getIncidentEdges(101).empty());
    assert(graph.getNeighbors(1).empty());
    assert(graph.getNeighbors(101).empty());

    std::cout << "testZeroDistance: PASSED\n";
}

void testNegativeDistance() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    graph.addNode(Node(101, "door", NodeType::DOOR));
    bool exceptionThrown = false;

    try {
        graph.addEdge(Edge(501, 1, 101, -1.5));
    }
    catch (const std::out_of_range&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);
    assert(graph.getNodeCount() == 2);
    assert(graph.getEdgeCount() == 0);
    assert(!graph.hasEdge(501));
    assert(graph.getNode(1).getName() == "cabin-1");
    assert(graph.getNode(101).getName() == "door");
    assert(graph.getIncidentEdges(1).empty());
    assert(graph.getIncidentEdges(101).empty());
    assert(graph.getNeighbors(1).empty());
    assert(graph.getNeighbors(101).empty());

    std::cout << "testNegativeDistance: PASSED\n";
}

void testNaNDistance() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    graph.addNode(Node(101, "door", NodeType::DOOR));

    const double nan = std::numeric_limits<double>::quiet_NaN();
    bool exceptionThrown = false;

    try {
        graph.addEdge(Edge(501, 1, 101, nan));
    }
    catch (const std::out_of_range&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);
    assert(graph.getNodeCount() == 2);
    assert(graph.getEdgeCount() == 0);
    assert(!graph.hasEdge(501));
    assert(!graph.edgeExists(1, 101));
    assert(graph.getIncidentEdges(1).empty());
    assert(graph.getIncidentEdges(101).empty());

    std::cout << "testNaNDistance: PASSED\n";
}

void testInfiniteDistance() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    graph.addNode(Node(101, "door", NodeType::DOOR));

    const double infinity = std::numeric_limits<double>::infinity();

    // Both positive and negative infinity must be rejected.
    for (double distance : {infinity, -infinity}) {
        bool exceptionThrown = false;

        try {
            graph.addEdge(Edge(501, 1, 101, distance));
        }
        catch (const std::out_of_range&) {
            exceptionThrown = true;
        }

        assert(exceptionThrown);
        assert(graph.getNodeCount() == 2);
        assert(graph.getEdgeCount() == 0);
        assert(!graph.hasEdge(501));
        assert(!graph.edgeExists(1, 101));
        assert(graph.getIncidentEdges(1).empty());
        assert(graph.getIncidentEdges(101).empty());
    }

    std::cout << "testInfiniteDistance: PASSED\n";
}

void testDuplicateConnection() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    graph.addNode(Node(101, "door", NodeType::DOOR));
    graph.addEdge(Edge(501, 1, 101, 1.5));
    bool exceptionThrown = false;

    try {
        graph.addEdge(Edge(502, 1, 101, 2.0));
    }
    catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);
    assert(graph.getNodeCount() == 2);
    assert(graph.getEdgeCount() == 1);
    assert(!graph.hasEdge(502));
    assert(graph.getEdge(501).getSourceId() == 1);
    assert(graph.getEdge(501).getDestinationId() == 101);
    assert(std::abs(graph.getEdge(501).getDistance() - 1.5) < 1e-9);
    assert(graph.getIncidentEdges(1) == std::vector<int>{501});
    assert(graph.getIncidentEdges(101) == std::vector<int>{501});
    assert(graph.getNeighbors(1) == std::vector<int>{101});
    assert(graph.getNeighbors(101) == std::vector<int>{1});

    std::cout << "testDuplicateConnection: PASSED\n";
}

void testReverseDuplicateConnection() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    graph.addNode(Node(101, "door", NodeType::DOOR));
    graph.addEdge(Edge(501, 1, 101, 1.5));
    bool exceptionThrown = false;

    try {
        graph.addEdge(Edge(502, 101, 1, 2.0));
    }
    catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);
    assert(graph.getNodeCount() == 2);
    assert(graph.getEdgeCount() == 1);
    assert(!graph.hasEdge(502));
    assert(graph.getEdge(501).getSourceId() == 1);
    assert(graph.getEdge(501).getDestinationId() == 101);
    assert(std::abs(graph.getEdge(501).getDistance() - 1.5) < 1e-9);
    assert(graph.getIncidentEdges(1) == std::vector<int>{501});
    assert(graph.getIncidentEdges(101) == std::vector<int>{501});
    assert(graph.getNeighbors(1) == std::vector<int>{101});
    assert(graph.getNeighbors(101) == std::vector<int>{1});

    std::cout << "testReverseDuplicateConnection: PASSED\n";
}

void testEdgeExistsBothDirections() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    graph.addNode(Node(101, "door", NodeType::DOOR));
    graph.addEdge(Edge(501, 1, 101, 1.5));

    assert(graph.edgeExists(1, 101));
    assert(graph.edgeExists(101, 1));
    assert(graph.getEdgeCount() == 1);

    std::cout << "testEdgeExistsBothDirections: PASSED\n";
}

void testEdgeDoesNotExist() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    graph.addNode(Node(101, "door", NodeType::DOOR));

    assert(!graph.edgeExists(1, 101));
    assert(!graph.edgeExists(101, 1));

    std::cout << "testEdgeDoesNotExist: PASSED\n";
}

void testEdgeExistsInvalidNode() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));

    assert(!graph.edgeExists(999, 1));
    assert(!graph.edgeExists(1, 999));
    assert(!graph.edgeExists(998, 999));
    assert(graph.getNodeCount() == 1);
    assert(graph.getEdgeCount() == 0);

    std::cout << "testEdgeExistsInvalidNode: PASSED\n";
}

void testGetIncidentEdges() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    graph.addNode(Node(101, "door", NodeType::DOOR));
    graph.addNode(Node(201, "lobby-hall", NodeType::JUNCTION));
    graph.addNode(Node(401, "main-exit", NodeType::EXIT));
    graph.addNode(Node(402, "side-exit", NodeType::EXIT));

    graph.addEdge(Edge(501, 1, 101, 1.5));
    graph.addEdge(Edge(502, 201, 101, 4.0));
    graph.addEdge(Edge(503, 201, 401, 2.0));
    graph.addEdge(Edge(504, 402, 201, 3.0));

    // An undirected edge belongs to the incident-edge lists of both endpoints.
    assert(graph.getIncidentEdges(1) == std::vector<int>{501});
    assert(graph.getIncidentEdges(401) == std::vector<int>{503});
    assert(graph.getIncidentEdges(402) == std::vector<int>{504});

    std::vector<int> doorEdges = graph.getIncidentEdges(101);
    std::vector<int> junctionEdges = graph.getIncidentEdges(201);
    std::sort(doorEdges.begin(), doorEdges.end());
    std::sort(junctionEdges.begin(), junctionEdges.end());

    const std::vector<int> expectedDoorEdges{501, 502};
    const std::vector<int> expectedJunctionEdges{502, 503, 504};
    assert(doorEdges == expectedDoorEdges);
    assert(junctionEdges == expectedJunctionEdges);
    assert(graph.getEdgeCount() == 4);

    std::cout << "testGetIncidentEdges: PASSED\n";
}

void testGetIncidentEdgesForIsolatedNode() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));

    assert(graph.getIncidentEdges(1).empty());

    std::cout << "testGetIncidentEdgesForIsolatedNode: PASSED\n";
}

void testGetIncidentEdgesInvalidNode() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    bool exceptionThrown = false;

    try {
        graph.getIncidentEdges(999);
    }
    catch (const std::out_of_range&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);
    assert(graph.getNodeCount() == 1);
    assert(graph.getIncidentEdges(1).empty());

    std::cout << "testGetIncidentEdgesInvalidNode: PASSED\n";
}

void testGetNeighbors() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    graph.addNode(Node(101, "door", NodeType::DOOR));
    graph.addNode(Node(201, "lobby-hall", NodeType::JUNCTION));
    graph.addNode(Node(401, "main-exit", NodeType::EXIT));
    graph.addNode(Node(402, "side-exit", NodeType::EXIT));

    // Mix edge directions to verify that the graph is undirected.
    graph.addEdge(Edge(501, 101, 1, 1.5));
    graph.addEdge(Edge(502, 201, 101, 4.0));
    graph.addEdge(Edge(503, 201, 401, 2.0));
    graph.addEdge(Edge(504, 402, 201, 3.0));

    assert(graph.getNeighbors(1) == std::vector<int>{101});
    assert(graph.getNeighbors(401) == std::vector<int>{201});
    assert(graph.getNeighbors(402) == std::vector<int>{201});

    std::vector<int> doorNeighbors = graph.getNeighbors(101);
    std::vector<int> junctionNeighbors = graph.getNeighbors(201);
    std::sort(doorNeighbors.begin(), doorNeighbors.end());
    std::sort(junctionNeighbors.begin(), junctionNeighbors.end());

    const std::vector<int> expectedDoorNeighbors{1, 201};
    const std::vector<int> expectedJunctionNeighbors{101, 401, 402};
    assert(doorNeighbors == expectedDoorNeighbors);
    assert(junctionNeighbors == expectedJunctionNeighbors);

    std::cout << "testGetNeighbors: PASSED\n";
}

void testGetNeighborsForIsolatedNode() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));

    assert(graph.getNeighbors(1).empty());

    std::cout << "testGetNeighborsForIsolatedNode: PASSED\n";
}

void testGetNeighborsInvalidNode() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    bool exceptionThrown = false;

    try {
        graph.getNeighbors(999);
    }
    catch (const std::out_of_range&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);
    assert(graph.getNodeCount() == 1);
    assert(graph.getNeighbors(1).empty());

    std::cout << "testGetNeighborsInvalidNode: PASSED\n";
}

void testFindNodesByName() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    graph.addNode(Node(101, "door", NodeType::DOOR));

    std::vector<int> nodeIds = graph.findNodesByName("cabin-1");

    assert(nodeIds.size() == 1);
    assert(nodeIds[0] == 1);

    std::cout << "testFindNodesByName: PASSED\n";
}

void testFindMultipleNodesByName() {
    Graph graph;
    graph.addNode(Node(1, "cabin", NodeType::ROOM));
    graph.addNode(Node(2, "cabin", NodeType::ROOM));
    graph.addNode(Node(3, "cabin", NodeType::ROOM));
    graph.addNode(Node(201, "lobby-hall", NodeType::JUNCTION));

    std::vector<int> nodeIds = graph.findNodesByName("cabin");
    std::sort(nodeIds.begin(), nodeIds.end()); // unordered_map has no fixed order.

    const std::vector<int> expectedIds{1, 2, 3};
    assert(nodeIds == expectedIds);
    assert(graph.findNodesByName("lobby-hall") == std::vector<int>{201});
    assert(graph.getNodeCount() == 4);

    std::cout << "testFindMultipleNodesByName: PASSED\n";
}

void testFindNonexistentNodeByName() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));

    assert(graph.findNodesByName("reception").empty());

    std::cout << "testFindNonexistentNodeByName: PASSED\n";
}

void testGetExits() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    graph.addNode(Node(101, "door", NodeType::DOOR));
    graph.addNode(Node(201, "lobby-hall", NodeType::JUNCTION));
    graph.addNode(Node(401, "main-exit", NodeType::EXIT));
    graph.addNode(Node(402, "side-exit", NodeType::EXIT));

    std::vector<int> exits = graph.getExits();

    assert(exits.size() == 2);
    assert(std::find(exits.begin(), exits.end(), 401) != exits.end());
    assert(std::find(exits.begin(), exits.end(), 402) != exits.end());

    std::cout << "testGetExits: PASSED\n";
}

void testGetNoExits() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    graph.addNode(Node(101, "door", NodeType::DOOR));
    graph.addNode(Node(201, "lobby-hall", NodeType::JUNCTION));

    assert(graph.getExits().empty());

    std::cout << "testGetNoExits: PASSED\n";
}

void testGraphConsistency() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    graph.addNode(Node(101, "door", NodeType::DOOR));
    graph.addNode(Node(201, "lobby-hall", NodeType::JUNCTION));
    graph.addNode(Node(401, "main-exit", NodeType::EXIT));
    graph.addNode(Node(402, "side-exit", NodeType::EXIT));

    graph.addEdge(Edge(501, 1, 101, 1.5));
    graph.addEdge(Edge(502, 101, 201, 4.0));
    graph.addEdge(Edge(503, 201, 401, 2.0));
    graph.addEdge(Edge(504, 201, 402, 3.0));

    assert(graph.getNodeCount() == 5);
    assert(graph.getEdgeCount() == 4);
    assert(graph.getIncidentEdges(1).size() == 1);
    assert(graph.getIncidentEdges(101).size() == 2);
    assert(graph.getIncidentEdges(201).size() == 3);
    assert(graph.getIncidentEdges(401).size() == 1);
    assert(graph.getIncidentEdges(402).size() == 1);
    assert(!graph.edgeExists(1, 401));

    // Every stored edge must appear at both endpoints and be traversable either way.
    for (int edgeId : {501, 502, 503, 504}) {
        const Edge& edge = graph.getEdge(edgeId);
        const int sourceId = edge.getSourceId();
        const int destinationId = edge.getDestinationId();
        const std::vector<int> sourceEdges = graph.getIncidentEdges(sourceId);
        const std::vector<int> destinationEdges = graph.getIncidentEdges(destinationId);

        assert(std::find(sourceEdges.begin(), sourceEdges.end(), edgeId) != sourceEdges.end());
        assert(std::find(destinationEdges.begin(), destinationEdges.end(), edgeId) != destinationEdges.end());
        assert(graph.edgeExists(sourceId, destinationId));
        assert(graph.edgeExists(destinationId, sourceId));
    }

    // In an undirected graph, the sum of node degrees equals twice the edge count.
    std::size_t totalDegree = 0;
    for (int nodeId : {1, 101, 201, 401, 402}) {
        const std::size_t incidentCount = graph.getIncidentEdges(nodeId).size();
        assert(incidentCount == graph.getNeighbors(nodeId).size());
        totalDegree += incidentCount;
    }
    assert(totalDegree == 2 * graph.getEdgeCount());

    std::vector<int> exits = graph.getExits();
    std::sort(exits.begin(), exits.end());
    const std::vector<int> expectedExits{401, 402};
    assert(exits == expectedExits);

    std::cout << "testGraphConsistency: PASSED\n";
}

void testDisplayGraph() {
    Graph graph;
    graph.addNode(Node(1, "cabin-1", NodeType::ROOM));
    graph.addNode(Node(101, "door", NodeType::DOOR));
    graph.addNode(Node(401, "main-exit", NodeType::EXIT)); // Isolated node.
    graph.addEdge(Edge(501, 1, 101, 1.5));

    std::ostringstream capturedOutput;
    std::streambuf* originalBuffer = std::cout.rdbuf(capturedOutput.rdbuf());

    try {
        graph.displayGraph();
    }
    catch (...) {
        std::cout.rdbuf(originalBuffer); // Restore output even if displayGraph throws.
        throw;
    }
    std::cout.rdbuf(originalBuffer);

    const std::string output = capturedOutput.str();

    // Search for key information instead of depending on unordered_map order.
    assert(output.find("EVACSIM GRAPH") != std::string::npos);
    assert(output.find("Total Nodes : 3") != std::string::npos);
    assert(output.find("Total Edges : 1") != std::string::npos);
    assert(output.find("Node ID : 1 | Name : cabin-1 | Type : ROOM") != std::string::npos);
    assert(output.find("Node ID : 101 | Name : door | Type : DOOR") != std::string::npos);
    assert(output.find("Node ID : 401 | Name : main-exit | Type : EXIT") != std::string::npos);
    assert(output.find("Edge ID: 501") != std::string::npos);
    assert(output.find("Neighbor: 101 (door)") != std::string::npos);
    assert(output.find("Neighbor: 1 (cabin-1)") != std::string::npos);
    assert(output.find("Distance: 1.5") != std::string::npos);
    assert(output.find("No connected edges.") != std::string::npos);

    std::cout << "testDisplayGraph: PASSED\n";
}

int main() {
    std::cout << "===== EVACSIM GRAPH TESTS =====\n\n";

    testEmptyGraph();

    testAddNode();
    testDuplicateNode();
    testMultipleNodes();
    testGetNode();
    testGetInvalidNode();

    testAddEdge();
    testAddMultipleEdges();
    testGetEdge();
    testGetInvalidEdge();

    testDuplicateEdgeId();
    testMissingSourceNode();
    testMissingDestinationNode();
    testSelfLoop();
    testZeroDistance();
    testNegativeDistance();
    testNaNDistance();
    testInfiniteDistance();
    testDuplicateConnection();
    testReverseDuplicateConnection();

    testEdgeExistsBothDirections();
    testEdgeDoesNotExist();
    testEdgeExistsInvalidNode();
    testGetIncidentEdges();
    testGetIncidentEdgesForIsolatedNode();
    testGetIncidentEdgesInvalidNode();
    testGetNeighbors();
    testGetNeighborsForIsolatedNode();
    testGetNeighborsInvalidNode();

    testFindNodesByName();
    testFindMultipleNodesByName();
    testFindNonexistentNodeByName();
    testGetExits();
    testGetNoExits();

    testGraphConsistency();
    testDisplayGraph();

    std::cout << "\nAll 36 Graph tests passed successfully.\n";

    return 0;
}
