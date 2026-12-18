# EvacSim — Emergency Evacuation Simulator

EvacSim is a **C++17** project for exploring building evacuation through graph algorithms and simulation. The current version models a fictional single-floor office as an **undirected, weighted graph**, identifies reachable exits, and finds the shortest-distance route to an exit.

**Current status:** Graph construction, BFS, Dijkstra, and their tests are implemented. **Person movement and evacuation-time simulation are not implemented yet.**

## Implemented Features

- Model rooms, doors, junctions, and exits as nodes connected by weighted edges.
- Find **all reachable exits** from a starting node using breadth-first search (BFS).
- Select the **nearest reachable exit by distance** and reconstruct its route using Dijkstra's algorithm.
- Use a shared floor builder in the application and tests.
- Run six CTest suites covering graph components, floor data, and routing.

## Floor Model

| Property | Value |
|---|---:|
| Floors | 1 |
| Fictional floor dimensions | 15 × 20 m |
| Nodes | 27 |
| Undirected edges | 32 |
| Rooms / doors / junctions | 8 / 9 / 7 |
| Exits | 3 (`401`, `402`, `403`) |
| Edge weights | Distances in metres |

The layout is based on `EvacSim_corrected_adjacency_matrix.xlsx`. The workbook is a **design reference**, not a runtime input: connections are defined in `src/FloorGraph.hpp`. Each physical connection is stored once and registered at both endpoints.

## Route Finding

```text
Starting node
     |
     v
BFS -> all reachable exits
     |
     v
Dijkstra -> shortest weighted route to a reachable exit
     |
     v
Exit ID + ordered path + total distance
```

BFS checks **connectivity**; Dijkstra considers **edge distances**. The application currently uses a fixed start node (`6` in `src/main.cpp`) and prints the route result.

Example from **Room 4**:

```text
Reachable exits: 401, 402, 403
Nearest exit: 403
Shortest path: 4 -> 114 -> 403
Total distance: 4 m
```

This calculates a route; it does **not** simulate a person's movement or evacuation time.

## Technology Stack

| Technology | Role | Status |
|---|---|---|
| C++17 | Graph and routing engine | In use |
| CMake / CTest | Build and local testing | In use |
| C++ `assert()` | Test checks | In use |
| Git / GitHub | Version control | In use |
| Python, Streamlit / Plotly | Analysis and dashboard | Future |
| VHDL / GHDL | Controller experiments | Future |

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
│   ├── Bfs.hpp
│   ├── Dijkstra.hpp
│   └── main.cpp
├── tests/
│   ├── node-test.cpp
│   ├── edge-test.cpp
│   ├── graph-test.cpp
│   ├── test-floor-graph.cpp
│   ├── bfs-test.cpp
│   └── dijkstra-test.cpp
├── CMakeLists.txt
├── .gitignore
└── Readme.md
```

- **`Node.hpp`, `Edge.hpp`, `Graph.hpp`** — Building graph model and validation.
- **`FloorGraph.hpp`** — Shared `buildFloorGraph()` function for the sample layout.
- **`Bfs.hpp`** — `findReachableExits(graph, startNodeId)`.
- **`Dijkstra.hpp`** — `findShortestExitPath(graph, startNodeId, reachableExits)`; returns exit, path, and distance.
- **`main.cpp`** — Builds the floor, runs both algorithms, and prints the result.

### Class Diagram

![EvacSim UML class diagram](docs/class%20diagram.png)

*The diagram describes the original graph model; newer routing functions may not appear in it yet.*

## Build and Run

**Requirements:** CMake 3.16+ and a C++17-compatible compiler (GCC/MinGW or MSVC).

Open PowerShell in the project root (`D:\EvacSim`):

```powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Debug
```

Run the app using the executable path created by your generator:

```powershell
.\build\EvacSim.exe         # MinGW Makefiles / single-configuration
.\build\Debug\EvacSim.exe   # Visual Studio / multi-configuration
```

CMake GUI configures and generates the build; it does not compile the executables by itself.

## Testing

The project has **six CTest suites** containing **75 test functions** in total.

| CTest suite | Test functions | Focus |
|---|---:|---|
| `NodeTests` | 7 | Node behavior |
| `EdgeTests` | 7 | Edge behavior |
| `GraphTests` | 36 | Graph operations and validation |
| `FloorGraphTests` | 10 | Layout data and connectivity |
| `BFSTests` | 7 | Reachability and edge cases |
| `DijkstraTests` | 8 | Shortest paths and BFS integration |
| **Total** | **75** | |

Run all suites from the project root:

```powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

These suites have been **reported as passing locally**. Tests use C++ `assert()`; no GoogleTest installation is required.

## Development Roadmap

**Completed**
- [x] Graph classes and single-floor representation
- [x] Graph and floor tests
- [x] BFS exit-reachability search and tests
- [x] Dijkstra shortest-path search and tests
- [x] BFS → Dijkstra integration in `main.cpp`
- [x] CMake/CTest registration for all six suites

**Next: Single-person evacuation simulation**
- [ ] Design an evacuee and simulation-state model
- [ ] Simulate movement along the selected path over time
- [ ] Define walking-speed and time-step assumptions
- [ ] Calculate evacuation time and test movement behavior

**Later:** Multiple people and congestion; hazards and rerouting; statistics and UI; optional emergency-controller prototype. DFS is **not required** for the current routing pipeline.

## Known Limitations

- The floor is fictional, static, and currently defined in C++; some node names are provisional.
- The start node is hardcoded; there is no interactive input or UI yet.
- Movement, evacuation timing, hazards, blocked routes, and congestion are not yet modeled.
- **Case-sensitivity issue:** The repository contains `src/Bfs.hpp`, but the BFS and Dijkstra test files currently include `../src/BFS.hpp`. Align these names before building on case-sensitive systems such as Linux.

## Disclaimer

EvacSim is an **educational and experimental project**, not a validated emergency-planning or life-safety system. Correct algorithm tests do not establish that its outputs are safe for real-world evacuation decisions.
