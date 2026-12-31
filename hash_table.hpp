//ไฟล์ที่ 2 Hash Table รวมยอดขาย

// Header Guard ป้องกันการ include ซ้ำ
#ifndef HASH_TABLE_HPP
//ประกาศสัญลักษณ์ HASH_TABLE_HPP
#define HASH_TABLE_HPP 

#include <unordered_map> // Hash Table สำหรับเก็บยอดขายสะสมแยกตาม product_id
#include <vector>        // Vector สำหรับเก็บข้อมูลไดนามิก
#include "types.hpp"     // ดึงโครงสร้างข้อมูล Transaction และ ProductSales มาใช้งาน

// คลาสจัดการการรวมยอดขายสะสมด้วย Hash Table
class SalesAggregator {
private:
    // ตัวแปร Hash Table (Key = product_id, Value = ProductSales)
    std::unordered_map<std::string, ProductSales> sales_table;

public:
    // ฟังก์ชันรับรายการซื้อ 1 รายการ แล้วนำไปบวกเพิ่มยอดขายสะสมใน Hash Table
    void processTransaction(const Transaction& tx) {
        // ค้นหารหัสสินค้าใน Hash Table
        auto it = sales_table.find(tx.product_id);

        // เช็กว่าเคยมีสินค้านี้ใน Hash Table แล้วหรือยัง
        if (it != sales_table.end()) {
            // กรณีมีอยู่แล้ว: นำจำนวนสินค้าบวกเพิ่มเข้ายอดขายสะสมเดิม
            it->second.total_sales += tx.quantity;
        } else {
            // กรณีเป็นสินค้าใหม่: เพิ่ม Node ใหม่ลงใน Hash Table
            sales_table[tx.product_id] = {
                tx.product_id,     // บันทึกรหัสสินค้า
                tx.product_name,   // บันทึกชื่อสินค้า
                tx.quantity        // กำหนดยอดขายเริ่มต้นด้วยจำนวนที่ซื้อครั้งนี้
            };
        }
    }
    // ฟังก์ชันดึงข้อมูลสินค้าที่รวมยอดขายแล้วออกมาเป็น Vector ส่งต่อให้เพื่อน
    std::vector<ProductSales> getAggregatedProducts() const {
        std::vector<ProductSales> product_list; // สร้าง Vector เปล่าสำหรับเก็บผลลัพธ์

        // จองพื้นที่ใน Vector เท่ากับขนาดสินค้าใน Hash Table เพื่อเพิ่มความเร็วในการทำงาน
        product_list.reserve(sales_table.size());

        // วนลูปคัดลอกข้อมูลสินค้าทีละตัวจาก Hash Table เข้า Vector
        for (const auto& pair : sales_table) {
            product_list.push_back(pair.second); // pair.second คือออบเจกต์ ProductSales
        }

        return product_list; // ส่ง Vector ข้อมูลสินค้ากลับออกไป
    }
};

#endif // HASH_TABLE_HPP // สิ้นสุด Header Guard
