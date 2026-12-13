#pragma once

#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

#include "Node.hpp"
#include "Edge.hpp"

class Graph {
private:
    std::unordered_map<int, Node> nodes;
    std::unordered_map<int, Edge> edges;
    std::unordered_map<int, std::vector<int>> adjacencyList;

public:
    Graph() {}

    bool hasNode(int nodeId) const {
        return nodes.find(nodeId) != nodes.end();
    }

    bool hasEdge(int edgeId) const {
        return edges.find(edgeId) != edges.end();
    }

    void addNode(Node node) {
        if (hasNode(node.getId())) {
            throw std::invalid_argument("Node ID already exists.");
        } else {
            nodes.emplace(node.getId(), node);
            adjacencyList.emplace(node.getId(), std::vector<int>{});
        }
    }

    void addEdge(Edge edge) {
        const int edgeId = edge.getId();
        const int sourceId = edge.getSourceId();
        const int destinationId = edge.getDestinationId();
        const double distance = edge.getDistance();

        // Reject invalid input before changing the graph.
        if (hasEdge(edgeId)) {
            throw std::invalid_argument("Edge ID already exists.");
        }

        if (!hasNode(sourceId) || !hasNode(destinationId)) {
            throw std::invalid_argument(
                "Source or destination node does not exist."
            );
        }

        if (sourceId == destinationId) {
            throw std::invalid_argument(
                "Source and destination must be different nodes."
            );
        }

        if (!std::isfinite(distance) || distance <= 0.0) {
            throw std::out_of_range(
                "Distance must be finite and greater than zero."
            );
        }

        if (edgeExists(sourceId, destinationId)) {
            throw std::invalid_argument(
                "An edge already connects these nodes."
            );
        }

        // Store one edge object.
        edges.emplace(edgeId, edge);

        // Register its ID at both endpoints.
        adjacencyList.at(sourceId).push_back(edgeId);
        adjacencyList.at(destinationId).push_back(edgeId);
    }

    const Node& getNode(int nodeId) const {
        return nodes.at(nodeId);
    }

    const Edge& getEdge(int edgeId) const {
        return edges.at(edgeId);
    }

    bool edgeExists(int sourceId, int destinationId) const {
        if (!hasNode(sourceId) || !hasNode(destinationId)) {
            return false;
        } else {
            for (int edgeId : adjacencyList.at(sourceId)) {
                const Edge& edge = getEdge(edgeId);
                if (edge.getOtherNodeId(sourceId) == destinationId) {
                    return true;
                }
            }
            return false;
        }
    }

    std::vector<int> getIncidentEdges(int nodeId) const {
        return adjacencyList.at(nodeId);
    }

    std::vector<int> getNeighbors(int nodeId) const {
        std::vector<int> neighborsList;
        for (int edgeId : getIncidentEdges(nodeId)) {
            const Edge& edge = getEdge(edgeId);
            neighborsList.push_back(edge.getOtherNodeId(nodeId));
        }
        return neighborsList;
    }

    std::vector<int> findNodesByName(const std::string& name) const {
        std::vector<int> nodeids;
        for (const auto& node : nodes) {
            if (name == node.second.getName()) {
                nodeids.push_back(node.first);
            }
        }
        return nodeids;
    }

    std::vector<int> getExits() const {
        std::vector<int> exitids;
        for (const auto& node : nodes) {
            if (node.second.isExit()) {
                exitids.push_back(node.first);
            }
        }
        return exitids;
    }

    void displayGraph() const {
        std::cout << "\n============================================================\n";
        std::cout << "                     EVACSIM GRAPH                          \n";
        std::cout << "============================================================\n";

        std::cout << "Total Nodes : " << getNodeCount() << '\n';
        std::cout << "Total Edges : " << getEdgeCount() << '\n';

        std::cout << "------------------------------------------------------------\n";

        for (const auto& node : nodes) {
            int nodeId = node.first;
            const Node& currentNode = node.second;

            std::string type;
            switch (currentNode.getType()) {
                case NodeType::ROOM:
                    type = "ROOM";
                    break;
                case NodeType::JUNCTION:
                    type = "JUNCTION";
                    break;
                case NodeType::EXIT:
                    type = "EXIT";
                    break;
                case NodeType::DOOR:
                    type = "DOOR";
                    break;
                default:
                    type = "UNKNOWN";
                    break;
            }

            std::cout << "\nNode ID : " << nodeId
                      << " | Name : " << currentNode.getName()
                      << " | Type : " << type << '\n';

            const auto incidentEdges = getIncidentEdges(nodeId);

            if (incidentEdges.empty()) {
                std::cout << "    No connected edges.\n";
                continue;
            }

            for (int edgeId : incidentEdges) {
                const Edge& edge = getEdge(edgeId);
                int neighborId = edge.getOtherNodeId(nodeId);
                const Node& neighbor = getNode(neighborId);

                std::cout << "    |-- Edge ID: " << edgeId
                          << " | Neighbor: " << neighborId
                          << " (" << neighbor.getName() << ")"
                          << " | Distance: " << edge.getDistance()
                          << '\n';
            }
        }

        std::cout << "\n============================================================\n";
    }

    std::size_t getNodeCount() const {
        return nodes.size();
    }

    std::size_t getEdgeCount() const {
        return edges.size();
    }
};
