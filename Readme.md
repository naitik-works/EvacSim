# EvacSim — Emergency Evacuation Simulator

## Overview

EvacSim is a modular, C++-based emergency evacuation simulation project designed to model human movement, evacuation routes, congestion, and environmental hazards within a building.

The project aims to explore how different evacuation strategies affect evacuation efficiency through algorithms, object-oriented programming, and statistical analysis.

## Project Objectives

- Represent building layouts using graph data structures.
- Implement graph traversal and shortest-path algorithms.
- Simulate individual and multi-person evacuation.
- Model congestion and dynamic environmental hazards.
- Analyse evacuation performance using statistical methods.
- Implement a simulated emergency controller using finite-state machines.

## Technology Stack

| Technology | Purpose |
|---|---|
| C++ | Core simulation engine |
| CMake | Build system |
| Git and GitHub | Version control |
| GoogleTest | Planned unit testing |
| Python | Planned statistical analysis |
| Streamlit and Plotly | Planned interactive dashboard |
| VHDL and GHDL | Planned digital controller simulation |

## Project Structure

```text
EvacSim/
├── docs/           # Project documentation
├── include/        # C++ header files
├── src/            # C++ source files
├── tests/          # Test cases
├── .gitignore
├── CMakeLists.txt
└── Readme.md
```

## Build and Run

### Prerequisites

- C++ compiler
- CMake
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

## Development Progress

- [x] Repository initialization
- [x] Project directory structure
- [x] CMake build configuration
- [x] Basic executable
- [ ] Fresh clone build verification
- [ ] Building graph representation
- [ ] Graph validation
- [ ] BFS and DFS
- [ ] Dijkstra's algorithm
- [ ] Single-person evacuation
- [ ] Multi-person evacuation and congestion
- [ ] Hazard modelling
- [ ] Dynamic rerouting
- [ ] Statistical analysis
- [ ] Emergency controller
- [ ] Interactive dashboard

## Project Status

Currently under active development.

**Current phase:** Project foundation and initialization.

## Disclaimer

EvacSim is an educational simulation project and is not intended for real-world emergency evacuation planning or safety-critical applications.