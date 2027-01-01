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
    // 5.กำหนดค่า K ที่ต้องการคัดเลือก และดึงเฉพาะ Top-K รายการ (เช่น K = 3) int K = 3; 
    std::vector<ProductSales> top_k = MergeSorter::getTopK(products, K);

    // 6. พิมพ์แสดงผลอันดับ Top-K สินค้าขายดีทางหน้าจอ Console
    std::cout << "=== Top-" << K << " Best-Selling Product Ranking (Merge Sort) ===\n";
    for (size_t i = 0; i < top_k.size(); i++) {
        std::cout << "Rank " << (i + 1) << ": " << top_k[i].product_name
                  << " (ID: " << top_k[i].product_id << ")"
                  << " - Total Sales: " << top_k[i].total_sales << " units\n";
    }
    return 0; // จบการทำงานของโปรแกรมอย่างสมบูรณ์
}
