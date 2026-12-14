# NBC-FOCP-KAREZ26-CPP
This is about C++ simulation for karez assignment
# KAREZ-26 (`KAREZ_600838.cpp`)

Single-file C++ simulation for **KAREZ-26** developed by **Nimra Shehzad** (CMS ID: `600838`, BS Artificial Intelligence, NUST Balochistan Campus, Quetta).

## Derived Parameters (`ID = 600838`)
- `N = 12`, `PCT = 67`, `VAR = 0`, `M = 14`, `Omega = 14000`
- `R = 15`, `C = 18`, `SM = 7`, `DIR = 6`, `KW = 2`, `KB = 3`
- `NR = 7`, `K = 27`

## Overview of Modules (Parts 0–6)
- **Part 0:** Deterministic parameter derivation and per-part RNG seeding (`startPart`) with warm-up draws and rolling signature updates (`addSignature`).
- **Part 1:** Mohalla generation (`H`, `S`, `F`, `R`), size bounds, unique 2-letter + 3-digit codes, coordinates, and water demand calculation.
- **Part 2:** Water allocation policies (`Policy A`, `Policy B`, `Policy C`) and linear vs. binary search benchmarks.
- **Part 3:** Recursive emergency tanker optimization comparing unpruned search, capacity-checked recursion, and suffix-priority branch-and-bound pruning.
- **Part 4:** `15 x 18` valley elevation grid with smoothing, bowl slope, wells, rocks, rainfall, downhill flow (`DIR = 6`), sink identification, and memoized vs. non-memoized recursion.
- **Part 5:** Reservoir network (`NR = 7`), distance-based pipe costs, Kruskal's Minimum Spanning Tree (MST) with DSU, landslide disruption (`1 - 6`), and emergency repair budget checks.
- **Part 6:** Valley report mapping mohallas to basins and an interactive command loop (`SHARE`, `TANKER`, `PIPES`, `BUDGET`, `TESTMAP`, `REPORT`, `QUIT`).

## Constraints & Structure
- Uses only `<iostream>` and `<iomanip>`.
- No STL containers, `std::string`, raw pointers, or mutable global variables.
- Modular functions under 50 lines and `main()` under 30 lines, using pass-by-reference parameters.

## Compilation & Execution
Compile in **Dev-C++** or via terminal:
```bash
g++ -std=c++17 KAREZ_600838.CPP -o KAREZ_600838
./KAREZ_600838
```

```bash
g++ -std=c++17 KAREZ_600838.cpp -o KAREZ_600838
./KAREZ_600838
