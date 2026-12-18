cmake_minimum_required(VERSION 3.16)

project(EvacSim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Main application
add_executable(EvacSim
    src/main.cpp
)

target_include_directories(EvacSim PRIVATE src)

# Enable automated testing
include(CTest)

if(BUILD_TESTING)

    # Node Tests
    add_executable(node-test
        tests/node-test.cpp
    )

    add_test(NAME NodeTests COMMAND node-test)

    # Edge Tests
    add_executable(edge-test
        tests/edge-test.cpp
    )

    add_test(NAME EdgeTests COMMAND edge-test)

    # Graph Tests
    add_executable(graph-test
        tests/graph-test.cpp
    )

    add_test(NAME GraphTests COMMAND graph-test)

    # Floor Graph Tests
    add_executable(test-floor-graph
        tests/test-floor-graph.cpp
    )
    # BFS Tests
    add_executable(bfs-test
    tests/bfs-test.cpp
    )

    add_test(NAME BFSTests COMMAND bfs-test)

    # Dijkstra Tests
    add_executable(dijkstra-test
    tests/dijkstra-test.cpp
    )

add_test(NAME DijkstraTests COMMAND dijkstra-test)

    add_test(NAME FloorGraphTests COMMAND test-floor-graph)

    # Keep assertions enabled for assertion-based tests.
    # MSVC and GCC/Clang require different compiler options.
    foreach(test_target
    node-test
    edge-test
    graph-test
    test-floor-graph
    bfs-test
    dijkstra-test
)
        if(MSVC)
            target_compile_options(${test_target} PRIVATE /UNDEBUG)
        else()
            target_compile_options(${test_target} PRIVATE -UNDEBUG)
        endif()
    endforeach()

endif()