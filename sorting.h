#ifndef SORTING_H
#define SORTING_H

#include <vector>
#include <functional>

/**
 * Represents a record with a key and associated data.
 * Used to demonstrate sorting stability with equal keys.
 */
struct Record {
    int key;           // The sorting key
    int original_id;   // Original position in input (to track stability)
    std::string data;  // Associated data

    Record(int k, int id, const std::string& d)
        : key(k), original_id(id), data(d) {}

    bool operator<(const Record& other) const {
        return key < other.key;
    }

    bool operator==(const Record& other) const {
        return key == other.key && original_id == other.original_id;
    }
};

/**
 * Bubble Sort - STABLE sort
 * Time: O(n²), Space: O(1)
 * Stable because we only swap adjacent elements when strictly less than
 */
void bubbleSort(std::vector<Record>& records);

/**
 * Selection Sort - UNSTABLE sort
 * Time: O(n²), Space: O(1)
 * Unstable because swapping non-adjacent elements can disrupt relative order
 */
void selectionSort(std::vector<Record>& records);

/**
 * Insertion Sort - STABLE sort
 * Time: O(n²), Space: O(1)
 * Stable because we insert elements without disturbing relative order of equal keys
 */
void insertionSort(std::vector<Record>& records);

/**
 * Quick Sort - UNSTABLE sort (in-place variant)
 * Time: O(n log n) avg, Space: O(log n)
 * Unstable because partitioning can reorder equal elements
 */
void quickSort(std::vector<Record>& records);

/**
 * Helper function to check if a sort is stable
 * Returns true if relative order of equal keys is preserved
 */
bool isStable(const std::vector<Record>& original,
              const std::vector<Record>& sorted);

#endif // SORTING_H
