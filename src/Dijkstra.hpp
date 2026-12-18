#pragma once

#include <algorithm>
#include <functional>
#include <queue>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "Graph.hpp"

struct DijkstraResult {
    bool found = false;
    int exitId = -1;
    double totalDistance = 0.0;
    std::vector<int> path;
};

inline DijkstraResult findShortestExitPath(
    const Graph& graph,
    int startNodeId,
    const std::vector<int>& reachableExits
) {
    if (!graph.hasNode(startNodeId)) {
        throw std::invalid_argument("Starting node does not exist.");
    }

    // Only the exits identified by BFS are considered.
    std::unordered_set<int> targetExits;
    for (int exitId : reachableExits) {
        if (!graph.hasNode(exitId) || !graph.getNode(exitId).isExit()) {
            throw std::invalid_argument("Target exit ID is invalid.");
        }
        targetExits.insert(exitId);
    }

    if (targetExits.empty()) {
        return {};
    }

    // The priority queue processes the smallest known distance first.
    using QueueEntry = std::pair<double, int>;

    std::priority_queue<
        QueueEntry,
        std::vector<QueueEntry>,
        std::greater<QueueEntry>
    > toVisit;

    std::unordered_map<int, double> distances;
    std::unordered_map<int, int> previousNode;

    distances[startNodeId] = 0.0;
    toVisit.push({0.0, startNodeId});

    while (!toVisit.empty()) {
        const auto [currentDistance, currentNodeId] = toVisit.top();
        toVisit.pop();

        // Ignore entries that have already been improved.
        if (currentDistance > distances.at(currentNodeId)) {
            continue;
        }

        // The first target exit removed from the queue is the closest.
        if (targetExits.count(currentNodeId) > 0) {
            std::vector<int> path;
            int nodeId = currentNodeId;

            while (nodeId != startNodeId) {
                path.push_back(nodeId);
                nodeId = previousNode.at(nodeId);
            }

            path.push_back(startNodeId);
            std::reverse(path.begin(), path.end());

            return {true, currentNodeId, currentDistance, path};
        }

        for (int edgeId : graph.getIncidentEdges(currentNodeId)) {
            const Edge& edge = graph.getEdge(edgeId);
            const int neighborId = edge.getOtherNodeId(currentNodeId);
            const double newDistance = currentDistance + edge.getDistance();

            const auto knownDistance = distances.find(neighborId);

            if (knownDistance == distances.end() ||
                newDistance < knownDistance->second) {
                distances[neighborId] = newDistance;
                previousNode[neighborId] = currentNodeId;
                toVisit.push({newDistance, neighborId});
            }
        }
    }

    return {}; // No target exit is reachable.
}