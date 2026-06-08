#include "sorting.h"

void bubbleSort(std::vector<Record>& records) {
    int n = records.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            // Only swap if STRICTLY less than (preserves stability)
            if (records[j].key > records[j + 1].key) {
                std::swap(records[j], records[j + 1]);
            }
        }
    }
}

void selectionSort(std::vector<Record>& records) {
    int n = records.size();
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (records[j].key < records[min_idx].key) {
                min_idx = j;
            }
        }
        // Swap non-adjacent elements (destroys stability)
        if (min_idx != i) {
            std::swap(records[i], records[min_idx]);
        }
    }
}

void insertionSort(std::vector<Record>& records) {
    int n = records.size();
    for (int i = 1; i < n; i++) {
        Record key = records[i];
        int j = i - 1;
        
        // Shift elements to the right (preserves stability)
        while (j >= 0 && records[j].key > key.key) {
            records[j + 1] = records[j];
            j--;
        }
        records[j + 1] = key;
    }
}

// Helper for quickSort
static int partition(std::vector<Record>& records, int low, int high) {
    int pivot_idx = low + (high - low) / 2;
    Record pivot = records[pivot_idx];
    
    // Move pivot to end
    std::swap(records[pivot_idx], records[high]);
    
    int i = low;
    for (int j = low; j < high; j++) {
        if (records[j].key < pivot.key) {
            std::swap(records[i], records[j]);
            i++;
        }
    }
    std::swap(records[i], records[high]);
    return i;
}

static void quickSortHelper(std::vector<Record>& records, int low, int high) {
    if (low < high) {
        int pi = partition(records, low, high);
        quickSortHelper(records, low, pi - 1);
        quickSortHelper(records, pi + 1, high);
    }
}

void quickSort(std::vector<Record>& records) {
    if (!records.empty()) {
        quickSortHelper(records, 0, records.size() - 1);
    }
}

bool isStable(const std::vector<Record>& original,
              const std::vector<Record>& sorted) {
    // Check if relative order of equal keys is preserved
    for (size_t i = 0; i < sorted.size(); i++) {
        for (size_t j = i + 1; j < sorted.size(); j++) {
            // If two records have the same key
            if (sorted[i].key == sorted[j].key) {
                // Find their original positions
                size_t orig_i = 0, orig_j = 0;
                for (size_t k = 0; k < original.size(); k++) {
                    if (original[k].original_id == sorted[i].original_id) {
                        orig_i = k;
                    }
                    if (original[k].original_id == sorted[j].original_id) {
                        orig_j = k;
                    }
                }
                // If order is reversed, sort is unstable
                if (orig_i > orig_j) {
                    return false;
                }
            }
        }
    }
    return true;
}
