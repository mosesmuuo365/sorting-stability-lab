# Sorting Stability Lab

An empirical study demonstrating which sorting algorithms are stable and which are unstable, using C++17.

## Project Overview

This project contains implementations of four classic sorting algorithms:
- **Bubble Sort** (Stable ✓)
- **Selection Sort** (Unstable ✗)
- **Insertion Sort** (Stable ✓)
- **Quick Sort** (Unstable ✗)

Each algorithm is tested with records containing duplicate keys to empirically verify stability.

## What is Sorting Stability?

A sorting algorithm is **stable** if it preserves the relative order of elements with equal keys. For example, if two records have the same sort key, a stable sort will keep them in their original relative order.

## Files

- **`sorting.h`** - Header file with algorithm declarations and Record structure
- **`sorting.cpp`** - Implementation of all four sorting algorithms
- **`test_sorting.cpp`** - Unit tests that verify stability empirically
- **`Makefile`** - Build configuration
- **`REPORT.md`** - Detailed analysis of stability in each algorithm

## Building & Running

### Using Makefile
```bash
make clean
make
make run
```

### Single Command (g++ / clang++)
```bash
g++ -std=c++17 -Wall -Wextra -O2 -o sorting_test sorting.cpp test_sorting.cpp && ./sorting_test
```

## Expected Output

The program will test all four sorting algorithms and display:
- Input records with keys and original IDs
- Sorted output
- Stability verdict (STABLE ✓ or UNSTABLE ✗)

## Key Results

| Algorithm      | Complexity | Stable? |
|----------------|------------|----------|
| Bubble Sort    | O(n²)      | YES ✓   |
| Selection Sort | O(n²)      | NO ✗    |
| Insertion Sort | O(n²)      | YES ✓   |
| Quick Sort     | O(n log n) | NO ✗    |

## System Requirements

- C++17 compatible compiler (GCC 7+, Clang 5+)
- Linux, macOS, or Windows environment
- Standard library only (no external dependencies)
