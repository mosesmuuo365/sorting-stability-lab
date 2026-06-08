#include <iostream>
#include <vector>
#include <cassert>
#include <iomanip>
#include "sorting.h"

// Helper function to print records
void printRecords(const std::vector<Record>& records, const std::string& label) {
    std::cout << label << ":\n";
    for (const auto& r : records) {
        std::cout << "  Key: " << r.key << ", OriginalID: " << r.original_id
                  << ", Data: " << r.data << "\n";
    }
    std::cout << "\n";
}

// Helper function to create test data with equal keys
std::vector<Record> createTestData() {
    std::vector<Record> records;
    records.push_back(Record(3, 0, "first"));
    records.push_back(Record(1, 1, "second"));
    records.push_back(Record(3, 2, "third"));
    records.push_back(Record(1, 3, "fourth"));
    records.push_back(Record(2, 4, "fifth"));
    records.push_back(Record(3, 5, "sixth"));
    records.push_back(Record(1, 6, "seventh"));
    return records;
}

void testBubbleSort() {
    std::cout << "========== BUBBLE SORT TEST ==========\n\n";
    std::vector<Record> original = createTestData();
    std::vector<Record> records = original;
    
    printRecords(records, "Before sorting");
    bubbleSort(records);
    printRecords(records, "After sorting");
    
    bool stable = isStable(original, records);
    std::cout << "Stability: " << (stable ? "STABLE ✓" : "UNSTABLE ✗") << "\n\n";
    
    assert(stable && "Bubble Sort should be stable!");
}

void testSelectionSort() {
    std::cout << "========== SELECTION SORT TEST ==========\n\n";
    std::vector<Record> original = createTestData();
    std::vector<Record> records = original;
    
    printRecords(records, "Before sorting");
    selectionSort(records);
    printRecords(records, "After sorting");
    
    bool stable = isStable(original, records);
    std::cout << "Stability: " << (stable ? "STABLE ✓" : "UNSTABLE ✗") << "\n\n";
}

void testInsertionSort() {
    std::cout << "========== INSERTION SORT TEST ==========\n\n";
    std::vector<Record> original = createTestData();
    std::vector<Record> records = original;
    
    printRecords(records, "Before sorting");
    insertionSort(records);
    printRecords(records, "After sorting");
    
    bool stable = isStable(original, records);
    std::cout << "Stability: " << (stable ? "STABLE ✓" : "UNSTABLE ✗") << "\n\n";
    
    assert(stable && "Insertion Sort should be stable!");
}

void testQuickSort() {
    std::cout << "========== QUICK SORT TEST ==========\n\n";
    std::vector<Record> original = createTestData();
    std::vector<Record> records = original;
    
    printRecords(records, "Before sorting");
    quickSort(records);
    printRecords(records, "After sorting");
    
    bool stable = isStable(original, records);
    std::cout << "Stability: " << (stable ? "STABLE ✓" : "UNSTABLE ✗") << "\n\n";
}

void testAllSorted() {
    std::cout << "========== VERIFICATION: All sorts are correctly sorted ==========\n\n";
    
    std::vector<Record> data1 = createTestData();
    std::vector<Record> data2 = createTestData();
    std::vector<Record> data3 = createTestData();
    std::vector<Record> data4 = createTestData();
    
    bubbleSort(data1);
    selectionSort(data2);
    insertionSort(data3);
    quickSort(data4);
    
    // Verify all are sorted by key
    for (const auto& records : {data1, data2, data3, data4}) {
        for (size_t i = 1; i < records.size(); i++) {
            assert(records[i - 1].key <= records[i].key && 
                   "Records not sorted correctly by key!");
        }
    }
    
    std::cout << "✓ All sorting algorithms correctly sort by key\n\n";
}

int main() {
    std::cout << "\n╔════════════════════════════════════════════════╗\n";
    std::cout << "║       SORTING STABILITY LAB - Unit Tests       ║\n";
    std::cout << "╚════════════════════════════════════════════════╝\n\n";
    
    testBubbleSort();
    testSelectionSort();
    testInsertionSort();
    testQuickSort();
    testAllSorted();
    
    std::cout << "╔════════════════════════════════════════════════╗\n";
    std::cout << "║          All tests completed successfully       ║\n";
    std::cout << "╚════════════════════════════════════════════════╝\n\n";
    
    return 0;
}
