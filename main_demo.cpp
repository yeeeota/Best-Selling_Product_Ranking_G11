//ไฟล์ที่ 4 main_demo.cpp โปรแกรมสาธิตการรันทั้งหมด


#include <iostream>       // นำเข้า Library สำหรับพิมพ์ข้อความออกหน้าจอ (std::cout)
#include <vector>         // นำเข้า std::vector
#include "types.hpp"      // ดึงโครงสร้างข้อมูลกลาง
#include "hash_table.hpp" // ดึง Hash Table
#include "merge_sort.hpp" // ดึง Merge Sort
int main() {
    // 1. จำลองประวัติการสั่งซื้อสินค้า (Dataset จำลอง)
    std::vector<Transaction> mock_data = {
        {"TX01", "P101", "Wireless Mouse", 2},
        {"TX02", "P102", "Mechanical Keyboard", 1},
        {"TX03", "P101", "Wireless Mouse", 5},
        {"TX04", "P103", "Gaming Monitor", 3},
        {"TX05", "P102", "Mechanical Keyboard", 4}
    };
    // 2. สร้างออบเจกต์ SalesAggregator และประมวลผลผ่าน Hash Table
    SalesAggregator aggregator;
    for (const auto& tx : mock_data) {
        aggregator.processTransaction(tx); // ส่งข้อมูลการซื้อทีละรายการเข้า Hash Table
    }
    // 3. ดึงผลสรุปยอดขายสินค้าออกมาเป็น Vector
    std::vector<ProductSales> products = aggregator.getAggregatedProducts();
    // 4. เรียงลำดับยอดขายสินค้าจากมากไปน้อยด้วย Merge Sort (Approach A)
    MergeSorter::sort(products);
    // 5. พิมพ์แสดงผลอันดับสินค้าขายดีทางหน้าจอ Console
    std::cout << "=== Best-Selling Product Ranking (Merge Sort) ===\n";
    for (size_t i = 0; i < products.size(); i++) {
        std::cout << "Rank " << (i + 1) << ": " << products[i].product_name
                  << " (ID: " << products[i].product_id << ")"
                  << " - Total Sales: " << products[i].total_sales << " units\n";
    }
    return 0; // จบการทำงานของโปรแกรมอย่างสมบูรณ์
}
