# EvacSim — Emergency Evacuation Simulator

## Overview

EvacSim is a modular **C++17** project for exploring building evacuation through graph algorithms and simulation. Its initial environment is a fictional, single-floor office represented as an undirected, weighted graph.

**Current status:** The building graph and its tests are implemented. Automatic route-finding and movement simulation have not yet been implemented.

## Project Goals

- Model rooms, doors, junctions, exits, and their connections.
- Implement BFS, DFS, and Dijkstra's shortest-path algorithm.
- Simulate individual and multi-person evacuation.
- Investigate congestion, hazards, and dynamic rerouting.
- Analyse simulation results with statistical methods and a dashboard.
- Explore an emergency controller using finite-state machines.

## Technology Stack

| Technology | Purpose | Status |
|---|---|---|
| C++17 | Graph implementation and future simulation engine | In use |
| CMake | Application build | In use |
| Git / GitHub | Version control | In use |
| C++ `assert()` | Unit and floor-graph tests | In use |
| CTest / GoogleTest | Test automation and framework | Planned |
| Python | Statistical analysis | Planned |
| Streamlit / Plotly | Interactive dashboard | Planned |
| VHDL / GHDL | Digital controller simulation | Planned |

## Building Graph

The first floor is a fictional **15 × 20 metre** office based on the corrected adjacency matrix in `EvacSim_corrected_adjacency_matrix.xlsx`.

| Property | Value |
|---|---:|
| Floors | 1 |
| Nodes | 27 |
| Edges | 32 |
| Rooms | 8 |
| Doors | 9 |
| Junctions | 7 |
| Exits | 3 (IDs `401`, `402`, `403`) |
| Representation | Undirected weighted graph using adjacency lists |
| Edge weights | Distances in metres |

Each physical connection is stored as **one edge** and registered at both endpoints. The corrected connections `4–114` (2.0 m) and `7–117` (3.5 m) are included. Node `8` connects directly to junction `201` (3.0 m).

The Excel workbook is a **design reference**, not a runtime input: the floor data is currently defined in C++.

## Architecture

- **`src/Node.hpp`** — Represents a room, door, junction, or exit.
- **`src/Edge.hpp`** — Represents a weighted connection between nodes.
- **`src/Graph.hpp`** — Manages nodes, edges, adjacency, exits, and validation.
- **`src/FloorGraph.hpp`** — Provides the shared `buildFloorGraph()` function for the current floor.
- **`src/main.cpp`** — Calls the shared builder, verifies basic counts, and displays the floor graph.

Both the application and `tests/test-floor-graph.cpp` call **the same** `buildFloorGraph()` function. The floor tests retain independent expected connections and distances, so they can detect mistakes in the shared floor definition.

The `Graph` class uses `std::unordered_map` and `std::vector` for storage. `FloorGraph.hpp` is currently header-only; no separate floor-builder `.cpp` file is required.

### UML Class Diagram

![EvacSim UML Class Diagram](docs/class%20diagram.png)

## Project Structure

```text
EvacSim/
├── docs/
│   └── class diagram.png
├── include/
├── src/
│   ├── Node.hpp
│   ├── Edge.hpp
│   ├── Graph.hpp
│   ├── FloorGraph.hpp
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

### Requirements

- C++17-compatible compiler (for example, GCC / MinGW)
- CMake 3.16 or later
- Git

From the project root:

```powershell
cmake -S . -B build
cmake --build build
```

Run the application on Windows:

```powershell
.\build\EvacSim.exe
```

With a multi-configuration generator, the executable may instead be at `build\Debug\EvacSim.exe`.

The application displays graph nodes, connections, and exits. **It does not yet calculate evacuation routes.**

## Testing

The project currently uses standalone assertion-based test executables following the Arrange–Act–Assert pattern.

| Test file | Test cases | Focus |
|---|---:|---|
| `tests/node-test.cpp` | 7 | Node properties and behaviour |
| `tests/edge-test.cpp` | 7 | Edge properties and behaviour |
| `tests/graph-test.cpp` | 36 | Graph operations, input validation, and consistency |
| `tests/test-floor-graph.cpp` | 10 | Floor nodes, connections, distances, exits, and reachability |
| **Total** | **60** | |

These test suites have been reported as passing locally. They are **not yet registered with CMake/CTest or continuous integration**.

### Run Tests Manually (Windows PowerShell)

Run from the project root after creating the `build` directory:

```powershell
cmake -S . -B build

g++ -std=c++17 -Wall -Wextra -pedantic tests/node-test.cpp -o build/node-test.exe
.\build\node-test.exe

g++ -std=c++17 -Wall -Wextra -pedantic tests/edge-test.cpp -o build/edge-test.exe
.\build\edge-test.exe

g++ -std=c++17 -Wall -Wextra -pedantic tests/graph-test.cpp -o build/graph-test.exe
.\build\graph-test.exe

g++ -std=c++17 -Wall -Wextra -pedantic tests/test-floor-graph.cpp -o build/test-floor-graph.exe
.\build\test-floor-graph.exe
```

**Do not use `-DNDEBUG` when compiling tests:** it disables `assert()` checks. Floor connectivity tests establish graph reachability, not real-world evacuation safety.

## Development Progress

### Completed

- [x] Repository setup and CMake application build
- [x] Single-floor design and corrected adjacency matrix
- [x] Object-oriented architecture and UML diagram
- [x] Node, Edge, and Graph classes
- [x] Full-floor graph (27 nodes, 32 edges, 3 exits)
- [x] Node and Edge unit tests (7 each)
- [x] Graph unit tests (36)
- [x] Floor graph tests (10)
- [x] Shared `FloorGraph.hpp` builder used by the application and floor tests

### Next

- [ ] Register test executables with CMake and CTest
- [ ] Consider GoogleTest and automated CI checks
- [ ] Implement and test breadth-first search (BFS)
- [ ] Implement and test depth-first search (DFS)
- [ ] Implement and test Dijkstra's shortest-path algorithm
- [ ] Implement single-person evacuation
- [ ] Implement multi-person evacuation and congestion
- [ ] Add hazards and dynamic rerouting
- [ ] Add statistical analysis, dashboard, and emergency-controller prototype

## Current Limitations

- The floor layout is hardcoded in `FloorGraph.hpp`; the application does not import Excel at runtime.
- Some node names and classifications remain provisional.
- Tests use `assert()` and are not integrated into CTest or CI.
- Route-finding, agent movement, congestion, and hazard simulation are not yet implemented.

## Disclaimer

EvacSim is an educational simulation project. Its graph and software tests **do not establish suitability for real-world emergency evacuation planning or safety-critical decisions**.
