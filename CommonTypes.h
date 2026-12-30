#ifndef COMMON\_TYPES\_H 
#define COMMON\_TYPES\_H 
#include <string>

// โครงสร้างข้อมูลประวัติการสั่งซื้อ (Input Data)
struct Transaction {
    std::string transaction_id;
    std::string product_id;
    int quantity;
};

// โครงสร้างข้อมูลสรุปยอดขายสินค้า (Aggregated Data)
struct ProductSales {
    std::string product_id;
    int total_sales;
};

#endif















