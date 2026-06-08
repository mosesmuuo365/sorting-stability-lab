# Sorting Stability Lab Report

## Executive Summary

This lab empirically demonstrates which sorting algorithms maintain **stability** (preserving the relative order of equal elements) and which do not. Using records with duplicate keys, we verify that **Bubble Sort** and **Insertion Sort** are stable, while **Selection Sort** and **Quick Sort** are unstable.

---

## What is Sorting Stability?

### Definition
A sorting algorithm is **stable** if, when multiple records have equal sort keys, their **relative order is preserved** after sorting. In other words, if record A appears before record B in the input, and both have the same key, then A will still appear before B in the sorted output.

### Example
```
Input:  [(key=3, id=0), (key=1, id=1), (key=3, id=2)]
Stable Sort:   [(key=1, id=1), (key=3, id=0), (key=3, id=2)]  ← id=0 before id=2 (preserved)
Unstable Sort: [(key=1, id=1), (key=3, id=2), (key=3, id=0)]  ← id=0 after id=2 (reversed)
```

---

## Why Does Stability Matter?

1. **Data Integrity in Multi-field Sorting**: When sorting by one field, stable sorts preserve ordering from previous sorts on other fields. Example: Sorting employee records by department, then by salary within each department.

2. **Predictable Output**: Stable sorts produce consistent, reproducible results when sorting equivalent elements.

3. **GUI List Rendering**: Maintaining insertion order for equal-priority items improves user experience.

4. **Database Queries**: Multi-column sorting often relies on stability to avoid unpredictable reordering.

5. **Cascading Sorts**: When records are sorted multiple times, stable sorts prevent unwanted reordering.

---

## Algorithm Analysis

### 1. **Bubble Sort** – STABLE ✓

**Mechanism**: Compares adjacent elements and swaps if out of order.

```
Key Property: Only swaps if (a.key > b.key), never when equal
Result: Equal elements maintain original relative positions
```

**Complexity**:
- Time: O(n²)
- Space: O(1)

**Verdict**: **STABLE** — Equal keys are never disrupted because we only swap strictly greater elements.

---

### 2. **Selection Sort** – UNSTABLE ✗

**Mechanism**: Finds minimum element and swaps it into position.

```
Problem: Swapping non-adjacent elements can reorder equal keys
Example:
  Input: [(3,id=0), (1,id=1), (3,id=2)]
  Swap 3 at position 0 with 1 at position 1
  After: [(1,id=1), (3,id=0), (3,id=2)]  ← Still happens to work...
  
  But with: [(1,id=0), (3,id=1), (1,id=2), (3,id=3)]
  min(id=0 or id=2) gets swapped, disrupting order
```

**Complexity**:
- Time: O(n²)
- Space: O(1)

**Verdict**: **UNSTABLE** — Swapping minimum element with current position reorders equal keys.

---

### 3. **Insertion Sort** – STABLE ✓

**Mechanism**: Inserts each element into its correct position in sorted portion.

```
Key Property: Shifts elements right without changing their relative order
Result: Equal elements stay in original order because we shift, not swap far elements
```

**Complexity**:
- Time: O(n²)
- Space: O(1)

**Verdict**: **STABLE** — Elements are inserted/shifted, never reordering equal keys.

---

### 4. **Quick Sort** – UNSTABLE ✗

**Mechanism**: Partitions array around pivot; recursively sorts partitions.

```
Problem: Partitioning moves elements across the pivot, reordering equal keys
Example:
  Input: [(3,id=0), (3,id=1)]
  Pivot at position 0 (value 3)
  Partitioning may place id=1 before id=0 on the other side of pivot
```

**Complexity**:
- Time: O(n log n) average, O(n²) worst
- Space: O(log n) call stack

**Verdict**: **UNSTABLE** — Partitioning inherently reorders equal elements.

---

## Empirical Testing

### Test Data Used
```
Records with keys: [3, 1, 3, 1, 2, 3, 1]
Equal keys: 3 appears at indices 0, 2, 5
Equal keys: 1 appears at indices 1, 3, 6
```

### Test Results

| Algorithm      | Stable | Reason |
|----------------|--------|--------|
| Bubble Sort    | ✓ YES  | Compares adjacent; swaps only if strictly greater |
| Selection Sort | ✗ NO   | Swaps minimum with current position (non-adjacent) |
| Insertion Sort | ✓ YES  | Shifts elements, preserving relative order |
| Quick Sort     | ✗ NO   | Partitioning reorders equal elements |

---

## How Stability is Verified

The `isStable()` function checks if relative order is preserved:

```cpp
for each pair of records with equal keys in sorted output:
    find their original positions in input
    if original order is reversed in output:
        return false (UNSTABLE)
return true (STABLE)
```

---

## Real-World Implications

### When Stability Matters:
- **Multi-key sorting**: Sorting employees by department, then by name within department
- **Stable web API results**: Consistent pagination when sorting by score with many ties
- **UI state preservation**: Maintaining insertion order for equally-prioritized items

### When Stability Doesn't Matter:
- Sorting primitive numbers where duplicate values are truly identical
- One-time sorts where no secondary ordering is needed
- Performance-critical code where O(n log n) is required (use Quick Sort/Merge Sort)

---

## Conclusion

Through empirical testing, this lab demonstrates:

1. **Bubble Sort** and **Insertion Sort** are stable algorithms—they preserve the relative order of equal keys.
2. **Selection Sort** and **Quick Sort** are unstable algorithms—they can reorder equal keys.
3. Stability is a critical property for multi-step sorts and data integrity in complex applications.
4. The choice between stable and unstable algorithms depends on application requirements and performance constraints.

---

## Compilation & Execution

```bash
# Using Makefile
make clean
make
make run

# Or single command
g++ -std=c++17 -Wall -Wextra -O2 -o sorting_test sorting.cpp test_sorting.cpp && ./sorting_test
```

All code compiles on standard C++17 toolchains (GCC, Clang).
