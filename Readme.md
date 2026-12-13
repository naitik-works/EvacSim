# EvacSim — Emergency Evacuation Simulator

## Overview

EvacSim is a modular, C++-based emergency evacuation simulation project designed to model human movement, evacuation routes, congestion, and environmental hazards within a building.

The project explores how different evacuation strategies affect evacuation efficiency through graph algorithms, object-oriented programming, and statistical analysis.

## Project Objectives

- Represent building layouts using graph data structures.
- Implement graph traversal and shortest-path algorithms.
- Simulate individual and multi-person evacuation.
- Model congestion and dynamic environmental hazards.
- Analyse evacuation performance using statistical methods.
- Implement a simulated emergency controller using finite-state machines.

## Technology Stack

| Technology | Purpose | Status |
|---|---|---|
| C++17 | Core simulation engine | In use |
| CMake | Build system | In use |
| Git and GitHub | Version control | In use |
| C++ Assertions | Unit testing | In use |
| GoogleTest and CTest | Automated testing framework | Planned |
| Python | Statistical analysis | Planned |
| Streamlit and Plotly | Interactive dashboard | Planned |
| VHDL and GHDL | Digital controller simulation | Planned |

## System Design

The initial simulation environment is a fictional single-floor office measuring 15 × 20 metres, represented as an undirected weighted graph.

### Building Graph Specifications

| Property | Value |
|---|---|
| Number of floors | 1 |
| Total nodes | 27 |
| Total edges | 32 |
| Rooms | 8 |
| Doors | 9 |
| Junctions | 7 |
| Exits | 3 |
| Graph representation | Adjacency list |
| Edge weight | Distance in metres |

### Core Architecture

- `Node` — Represents rooms, doors, junctions, and exits.
- `Edge` — Represents weighted physical connections between nodes.
- `Graph` — Manages nodes, edges, adjacency relationships, exit identification, and input validation.

Each physical edge is stored only once and registered at both endpoints, allowing both directions to share future congestion and hazard properties.

The implementation uses `std::unordered_map` and `std::vector` for graph storage and adjacency management.

### UML Class Diagram

![EvacSim UML Class Diagram](docs/class%20diagram.png)

## Project Structure

```text
EvacSim/
├── docs/
├── include/
├── src/
│   ├── Node.hpp
│   ├── Edge.hpp
│   ├── Graph.hpp
│   └── main.cpp
├── tests/
│   ├── node-test.cpp
│   ├── edge-test.cpp
│   ├── graph-test.cpp
│   └── test-floor-graph.cpp
├── .gitignore
├── CMakeLists.txt
└── Readme.md
```

## Build and Run

### Prerequisites

- C++17-compatible compiler
- CMake 3.16 or later
- Git

### Build

```bash
git clone https://github.com/naitik-works/EvacSim.git
cd EvacSim
cmake -S . -B build
cmake --build build
```

### Run (Windows)

```powershell
.\build\EvacSim.exe
```

For multi-configuration builds, the executable may be located at `build\Debug\EvacSim.exe`.

### Expected Output

```text
=============================
        EVACSIM GRAPH
=============================
Total Nodes : 27
Total Edges : 32
Total Exits : 3
Exit IDs    : 401, 402, 403
```

The current implementation displays the building graph and its adjacency relationships. Automatic route calculation is planned for a subsequent development phase.

## Automated Testing

EvacSim currently uses assertion-based unit testing following the Arrange, Act, Assert (AAA) pattern.

| Test suite | Test functions | Status |
|---|---:|---|
| Node unit tests | 7 | Passed |
| Edge unit tests | 7 | Passed |
| Graph unit tests | — | Pending |
| Full-floor validation | — | Pending |

**Total passing test functions: 14**, based on local execution.

### Run Unit Tests

Using GCC or MinGW from the project root after completing the build steps:

```powershell
g++ -std=c++17 tests/node-test.cpp -o build/node-test.exe
.\build\node-test.exe

g++ -std=c++17 tests/edge-test.cpp -o build/edge-test.exe
.\build\edge-test.exe
```

Assertions must remain enabled when running these tests. GoogleTest and CTest integration is planned.

## Development Progress

- [x] Repository initialization and project structure
- [x] CMake build configuration
- [x] Building floor plan design
- [x] Weighted graph modelling
- [x] Adjacency matrix and adjacency list preparation
- [x] Object-oriented architecture and UML design
- [x] Node, Edge, and Graph implementation
- [x] Complete building graph implementation
- [x] Manual graph verification
- [x] Node unit testing
- [x] Edge unit testing
- [ ] Graph unit testing and input validation testing
- [ ] Full-floor automated validation
- [ ] GoogleTest and CTest integration
- [ ] Breadth-First Search (BFS)
- [ ] Depth-First Search (DFS)
- [ ] Dijkstra's shortest-path algorithm
- [ ] Single-person evacuation
- [ ] Multi-person evacuation and congestion
- [ ] Hazard modelling and dynamic rerouting
- [ ] Statistical analysis
- [ ] Emergency controller
- [ ] Interactive dashboard

## Project Status

**Status:** Under active development.

**Completed phase:** Project foundation, system design, and building graph implementation.

**Current phase:** Automated testing and graph validation.

**Next phase:** Graph traversal and shortest-path algorithms.

## Disclaimer

EvacSim is an educational simulation project and is not intended for real-world emergency evacuation planning or safety-critical applications. Software testing does not establish the real-world validity of simulation results.
