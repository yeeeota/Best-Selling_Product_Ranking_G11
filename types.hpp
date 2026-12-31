//ไฟล์ที่ 1 โครงสร้างข้อมูลกลาง types.hpp (ออกแบบระบบและรูปแบบข้อมูล)

#ifndef TYPES_HPP // ตรวจสอบว่าสัญลักษณ์ TYPES_HPP เคยถูกประกาศหรือยัง (ป้องกันการ include ไฟล์ซ้ำ)
#define TYPES_HPP // ประกาศสัญลักษณ์ TYPES_HPP สำหรับทำ Header Guard
#include <string> // นำเข้า Library สำหรับใช้งานตัวแปรข้อความ (std::string)

// นิยามโครงสร้างข้อมูลสำหรับรายการซื้อสินค้า 1 รายการจาก Dataset
struct Transaction {
    std::string transaction_id; // ตัวแปรเก็บรหัสอ้างอิงรายการสั่งซื้อ (เช่น "TX001")
    std::string product_id;     // ตัวแปรเก็บรหัสสินค้า (เช่น "P101")
    std::string product_name;   // ตัวแปรเก็บชื่อสินค้า (เช่น "Wireless Mouse")
    int quantity;               // ตัวแปรเก็บจำนวนสินค้าที่ถูกซื้อในรายการนี้ (เช่น 2)
};
// นิยามโครงสร้างข้อมูลสำหรับสรุปยอดขายสะสมของสินค้าแต่ละชนิด
struct ProductSales {
    std::string product_id;     // ตัวแปรเก็บรหัสสินค้า (ใช้เป็น Key ในการอ้างอิง)
    std::string product_name;   // ตัวแปรเก็บชื่อสินค้า
    int total_sales;            // ตัวแปรเก็บยอดขายสะสมรวมทั้งหมดของสินค้านี้
};
#endif // TYPES_HPP // ปิด Header Guard











