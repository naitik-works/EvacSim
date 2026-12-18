#pragma once

#include <algorithm>
#include <queue>
#include <stdexcept>
#include <unordered_set>
#include <vector>

#include "Graph.hpp"

inline std::vector<int> findReachableExits(const Graph& graph, int startNodeId) {
    if (!graph.hasNode(startNodeId)) {
        throw std::invalid_argument("Starting node does not exist.");
    }

    std::queue<int> toVisit;
    std::unordered_set<int> visited;
    std::vector<int> reachableExits;

    toVisit.push(startNodeId);
    visited.insert(startNodeId);

    while (!toVisit.empty()) {
        const int currentNodeId = toVisit.front();
        toVisit.pop();

        if (graph.getNode(currentNodeId).isExit()) {
            reachableExits.push_back(currentNodeId);
        }

        for (int neighborId : graph.getNeighbors(currentNodeId)) {
            if (visited.insert(neighborId).second) {
                toVisit.push(neighborId);
            }
        }
    }

    std::sort(reachableExits.begin(), reachableExits.end());
    return reachableExits;
}
