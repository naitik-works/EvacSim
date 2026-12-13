#pragma once
using namespace std;
#include <string>

enum class NodeType {
    ROOM,
    DOOR,
    JUNCTION,
    EXIT
};

class Node {
   private:
   int id;
   string name;
   NodeType type;
   public:
    Node(int id, string name, NodeType type) : id(id), name(name), type(type) {}

    int getId() const {
        return id;
    }

    string getName() const {
        return name;
    }

    NodeType getType() const {
        return type;
    }
    bool isExit() const {
        return type == NodeType::EXIT;
    }
};
