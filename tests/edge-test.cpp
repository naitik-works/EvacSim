#include "../src/Edge.hpp"
#include <cassert>
#include <iostream>
#include <cmath>
#include <stdexcept>

void testGetId() {
    Edge edge(401, 1, 101, 1.5);

    assert(edge.getId() == 401);

    std::cout << "testGetId: PASSED\n";
}

void testGetSourceId() {
    Edge edge(1, 1, 101, 1.5);
    assert(edge.getSourceId()==1);

    std::cout << "testGetSourceId: PASSED\n";

}

void testGetDestinationId() {
    Edge edge(1, 1, 101, 1.5);
    assert(edge.getDestinationId()==101);

    std::cout << "testGetDestinationId: PASSED\n";


}

void testGetDistance() {
    Edge edge(1, 1, 101, 1.5);
    assert(std::abs(edge.getDistance() - 1.5) < 1e-9);

      std::cout << "testGetDistance: PASSED\n";
}

void testOtherNodeFromSource() {
     Edge edge(1, 1, 101, 1.5);
     
    assert(edge.getOtherNodeId(1)==101);

     std::cout << "testOtherNodeFromSource: PASSED\n";
    
}

void testOtherNodeFromDestination() {
    Edge edge(1, 1, 101, 1.5);
     
    assert(edge.getOtherNodeId(101)==1);

     std::cout << "testOtherNodeFromDestination: PASSED\n";
    
    
}

void testInvalidEndpoint() {
    Edge edge(1, 1, 101, 1.5);

    bool exceptionThrown = false;

    try {
        edge.getOtherNodeId(999);
    }
    catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);

    std::cout << "testInvalidEndpoint: PASSED\n";
}

int main() {
    std::cout << "===== EVACSIM EDGE TESTS =====\n\n";

    testGetId();
    testGetSourceId();
    testGetDestinationId();
    testGetDistance();
    testOtherNodeFromSource();
    testOtherNodeFromDestination();
    testInvalidEndpoint();

    std::cout << "\nAll Edge tests passed successfully.\n";

    return 0;
}