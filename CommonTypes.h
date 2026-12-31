#ifndef COMMON\_TYPES\_H 
#define COMMON\_TYPES\_H 
#include <string>

// 1.โครงสร้างข้อมูลประวัติการสั่งซื้อ (Input Data Format) 
// ใช้อ่านข้อมูล Raw Dataset เข้ามาในระบบ 

struct Transaction { 
    std::string transaction\_id; // รหัสอ้างอิงรายการสั่งซื้อ (เช่น "TX001") 
    std::string product\_id; // รหัสสินค้า (เช่น "P\_Laptop") 
    int quantity; // จำนวนชิ้นที่สั่งซื้อในรายการนั้น 
    };


// 2.โครงสร้างข้อมูลสรุปยอดขายสินค้า (Aggregated Sales Format) 
// เป็นอินเทอร์เฟซกลางส่งต่อให้ M2, M3 และ M4 

struct ProductSales { 
    std::string product\_id; // รหัสสินค้า 
    int total\_sales; // ยอดขายสุทธิรวมสะสมจาก Hash Table










