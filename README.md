# Cyclone Puzzle Solver (NEON Optimized)

A high-performance puzzle solver written in C++ for searching large key spaces, optimized for ARMv8 architecture with NEON and Crypto extensions.

## Features
- Modular and extensible C++ architecture.
- Puzzle data loading from `puzzles.csv`.
- High-performance SHA256 implementation using ARM NEON intrinsics.
- Multi-threaded processing for maximum CPU utilization.
- Real-time progress reporting.
- Checkpoint system to resume searches.

## How to Build
Ensure you have the required libraries (`libsecp256k1-dev`, `build-essential` or `clang`).
```bash
make
