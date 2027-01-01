#include <iostream>
#include <vector>
#include "types.hpp"
#include "hash_table.hpp"
#include "merge_sort.hpp"
#include "min_heap.hpp"

int main() {
    // จำลองข้อมูลเหมือนใน main_demo.cpp ของ M1
    std::vector<Transaction> mock_data = {
        {"TX01", "P101", "Wireless Mouse", 2},
        {"TX02", "P102", "Mechanical Keyboard", 1},
        {"TX03", "P101", "Wireless Mouse", 5},
        {"TX04", "P103", "Gaming Monitor", 3},
        {"TX05", "P102", "Mechanical Keyboard", 4},
        {"TX06", "P104", "USB-C Hub", 8},
        {"TX07", "P105", "Webcam", 6}
    };

    // 1. รวมยอดขายด้วย Hash Table ของ M1
    SalesAggregator aggregator;
    for (const auto& tx : mock_data) {
        aggregator.processTransaction(tx);
    }
    std::vector<ProductSales> products = aggregator.getAggregatedProducts();

    int k = 3; // ทดลองหา Top-3

    // 2. Approach A: Merge Sort ของ M1
    std::vector<ProductSales> productsA = products;
    MergeSorter::sort(productsA);
    int limit = std::min(k, static_cast<int>(productsA.size()));
    std::vector<ProductSales> topA(productsA.begin(), productsA.begin() + limit);

    // 3. Approach B: Min Heap ของ M2
    std::vector<ProductSales> topB = TopKSelector::selectTopK(products, k);

    // 4. เปรียบเทียบผลลัพธ์
    std::cout << "=== Top-" << k << " Comparison ===\n";
    bool isMatch = (topA.size() == topB.size());
    for (size_t i = 0; i < topB.size(); i++) {
        std::cout << "Rank " << (i + 1) << " | "
                  << "A: " << topA[i].product_id << " (" << topA[i].total_sales << ") | "
                  << "B: " << topB[i].product_id << " (" << topB[i].total_sales << ")\n";
        if (i < topA.size() && (topA[i].product_id != topB[i].product_id ||
                                topA[i].total_sales != topB[i].total_sales)) {
            isMatch = false;
        }
    }
    std::cout << "\nResult: " << (isMatch ? "MATCH (ตรงกันทุกอันดับ!)" : "MISMATCH") << "\n";
    return 0;
}
