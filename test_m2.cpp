#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include "types.hpp"
#include "hash_table.hpp"
#include "merge_sort.hpp"
#include "min_heap.hpp"

// ฟังก์ชันช่วยรันทดสอบ 1 เคส และเปรียบเทียบ Approach A (Merge Sort) vs Approach B (Min Heap)
bool runTestCase(const std::string& caseName, const std::vector<Transaction>& data, int k) {
    // 1. รวมยอดขายด้วย Hash Table ของ M1
    SalesAggregator aggregator;
    for (const auto& tx : data) {
        aggregator.processTransaction(tx);
    }
    std::vector<ProductSales> products = aggregator.getAggregatedProducts();

    // 2. Approach A: Merge Sort ของ M1 (ป้องกัน k ติดลบ หรือมากกว่าขนาด vector)
    std::vector<ProductSales> productsA = products;
    MergeSorter::sort(productsA);
    int safeK = std::max(0, std::min(k, static_cast<int>(productsA.size())));
    std::vector<ProductSales> topA(productsA.begin(), productsA.begin() + safeK);

    // 3. Approach B: Min Heap ของ M2
    std::vector<ProductSales> topB = TopKSelector::selectTopK(products, k);

    // 4. เปรียบเทียบผลลัพธ์อย่างปลอดภัย (ป้องกัน Out-of-Bounds)
    bool isMatch = (topA.size() == topB.size());
    std::cout << "=== " << caseName << " (k=" << k << ", unique M=" << products.size() << ") ===\n";

    size_t maxLen = std::max(topA.size(), topB.size());
    if (maxLen == 0) {
        std::cout << "  (Empty result)\n";
    }

    for (size_t i = 0; i < maxLen; i++) {
        std::cout << "  Rank " << (i + 1) << " | A: ";
        if (i < topA.size()) {
            std::cout << topA[i].product_id << " (" << topA[i].total_sales << ")";
        } else {
            std::cout << "-";
        }

        std::cout << " | B: ";
        if (i < topB.size()) {
            std::cout << topB[i].product_id << " (" << topB[i].total_sales << ")";
        } else {
            std::cout << "-";
        }
        std::cout << "\n";

        if (i < topA.size() && i < topB.size()) {
            if (topA[i].product_id != topB[i].product_id ||
                topA[i].total_sales != topB[i].total_sales) {
                isMatch = false;
            }
        } else {
            isMatch = false;
        }
    }

    std::cout << "  Result: " << (isMatch ? "PASS (MATCH)" : "FAIL (MISMATCH)") << "\n\n";
    return isMatch;
}

int main() {
    std::vector<Transaction> normal_data = {
        {"TX01", "P101", "Wireless Mouse", 2},
        {"TX02", "P102", "Mechanical Keyboard", 1},
        {"TX03", "P101", "Wireless Mouse", 5},
        {"TX04", "P103", "Gaming Monitor", 3},
        {"TX05", "P102", "Mechanical Keyboard", 4},
        {"TX06", "P104", "USB-C Hub", 8},
        {"TX07", "P105", "Webcam", 6}
    };

    std::vector<Transaction> empty_data = {};

    std::vector<Transaction> tie_data = {
        {"TX01", "P202", "Mousepad", 5},
        {"TX02", "P201", "Cable", 5},
        {"TX03", "P203", "Stand", 5},
        {"TX04", "P204", "Lamp", 10}
    };

    int passed = 0;
    int total = 6;
    //การทดสอบ Edge Cases
    if (runTestCase("Case 1: Normal (K < M)", normal_data, 3)) passed++;
    if (runTestCase("Case 2: Empty Data (N = 0)", empty_data, 3)) passed++;
    if (runTestCase("Case 3: K = 0", normal_data, 0)) passed++;
    if (runTestCase("Case 4: K = 1", normal_data, 1)) passed++;
    if (runTestCase("Case 5: K > M (K = 10)", normal_data, 10)) passed++;
    if (runTestCase("Case 6: Tie-breaking (Equal Sales)", tie_data, 3)) passed++;

    std::cout << "========================================\n";
    std::cout << "Summary: " << passed << " / " << total << " Test Cases Passed.\n";
    return 0;
}
