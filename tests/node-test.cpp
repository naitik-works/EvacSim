#include "../src/Node.hpp"
#include <cassert>
#include <iostream>

void testGetId() {
    Node node(1, "cabin-1", NodeType::ROOM);

    assert(node.getId() == 1);

    std::cout << "testGetId: PASSED\n";
}

void testGetName() {
  Node node(2,"reception",NodeType::ROOM);

  assert(node.getName()=="reception");

  std::cout << "testGetName: PASSED\n";
}

void testGetType() {
     Node node(1, "cabin-1", NodeType::ROOM);

     assert(node.getType()==NodeType::ROOM);


  std::cout << "testGetType: PASSED\n";
     
}

void testRoomIsNotExit() {
        Node node(1, "cabin-1", NodeType::ROOM);
    

    assert(!node.isExit());
    
 std::cout << "testRoomIsNotExit: PASSED\n";
}

void testDoorIsNotExit() {
      Node node(1, "cabin'sdoor", NodeType::DOOR);

      assert(!node.isExit());
 std::cout << "testDoorIsNotExit: PASSED\n";
      
}

void testJunctionIsNotExit() {
      Node node(201, "lobby-hall", NodeType::JUNCTION);

      assert(!node.isExit());
 std::cout << "testJunctionIsNotExit: PASSED\n";
      
}

void testExitIsExit() {
    Node node1(401,"Main-Exit",NodeType::EXIT);
    assert(node1.isExit());

 std::cout << "testExitIsExit: PASSED\n";
}

int main() {

    std::cout << "===== EVACSIM NODE TESTS =====\n\n";

    testGetId();
    testGetName();
    testGetType();
     testRoomIsNotExit();
    testDoorIsNotExit();
    testExitIsExit();
    testJunctionIsNotExit();
std::cout << "\nAll Node tests passed successfully.\n";   
assert(1 == 2);  // Temporary CI failure verification
    return 0;
}
