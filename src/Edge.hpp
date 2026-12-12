#pragma once
using namespace std;
#include <iostream>

class Edge{
    int id;
   int sourceId;
   int destinationId;
   double distance;
   
public :
Edge(int id, int sourceId, int destinationId, double distance) : id(id), sourceId(sourceId), destinationId(destinationId), distance(distance) {}

    int getId() const {
        return id;
    }

    int getSourceId() const {
        return sourceId;
    }

    int getDestinationId() const {
        return destinationId;
    }

    double getDistance() const {
        return distance;
    }
    int getOtherNodeId(int nodeId) const {
        if (nodeId == sourceId) {
            return destinationId;
        } else if (nodeId == destinationId) {
            return sourceId;
        } else {
            throw invalid_argument("Node ID is not part of this edge.");
        }
    }
};