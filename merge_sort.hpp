// ไฟล์ที่ 3 Merge Sort จัดอันดับสินค้าขายดี - Approach A

#ifndef MERGE_SORT_HPP // Header Guard ป้องกันการ include ซ้ำ
#define MERGE_SORT_HPP // ประกาศสัญลักษณ์ MERGE_SORT_HPP
#include "types.hpp" // ดึงประเภทข้อมูล ProductSales มาใช้งาน
#include <vector>    // ดึง std::vector มาใช้งาน
#include <algorithm>
// คลาสสำหรับการเรียงลำดับด้วย Merge Sort
class MergeSorter {
private:
    // ฟังก์ชันผสาน (Merge) ข้อมูล 2 ส่วนที่เรียงแล้วเข้าด้วยกัน (เรียงจากมากไปน้อย)
    static void merge(std::vector<ProductSales>& arr, int left, int mid, int right) {
        int n1 = mid - left + 1; // คำนวณจำนวนข้อมูลในฝั่งซ้าย
        int n2 = right - mid;    // คำนวณจำนวนข้อมูลในฝั่งขวา
        // สร้าง Vector ชั่วคราวสำหรับเก็บข้อมูลฝั่งซ้ายและฝั่งขวา
        std::vector<ProductSales> L(n1);
        std::vector<ProductSales> R(n2);
        // คัดลอกข้อมูลใส่ Vector ชั่วคราวฝั่งซ้าย L
        for (int i = 0; i < n1; i++) L[i] = arr[left + i];
        // คัดลอกข้อมูลใส่ Vector ชั่วคราวฝั่งขวา R
        for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];
        int i = 0;    // ตัวชี้ตำแหน่งใน Vector L
        int j = 0;    // ตัวชี้ตำแหน่งใน Vector R
        int k = left; // ตัวชี้ตำแหน่งที่จะบันทึกกลับลงใน Vector หลัก arr

        // วนลูปเปรียบเทียบข้อมูลและนำตัวที่ยอดขายมากกว่าลงก่อน
        while (i < n1 && j < n2) {
             // เรียงยอดขายจากมากไปน้อย หากเท่ากันให้เรียงรหัสสินค้าจากน้อยไปมาก
             if (L[i].total_sales > R[j].total_sales ||
                 (L[i].total_sales == R[j].total_sales &&
                  L[i].product_id <= R[j].product_id)) {
                arr[k] = L[i]; // นำข้อมูลจากฝั่งซ้ายวางลงใน Vector หลัก
                i++;           // เลื่อนตัวชี้ฝั่งซ้ายไปตำแหน่งถัดไป
            } else {
                arr[k] = R[j]; // นำข้อมูลจากฝั่งขวาวางลงใน Vector หลัก
                j++;           // เลื่อนตัวชี้ฝั่งขวาไปตำแหน่งถัดไป
            }
            k++;               // เลื่อนตัวชี้ใน Vector หลักไปตำแหน่งถัดไป
        }
        // คัดลอกข้อมูลที่เหลือในฝั่งซ้าย (ถ้ามี)
        while (i < n1) {
            arr[k] = L[i];
            i++;
            k++;
        }
        // คัดลอกข้อมูลที่เหลือในฝั่งขวา (ถ้ามี)
        while (j < n2) {
            arr[k] = R[j];
            j++;
            k++;
        }
    }
    // ฟังก์ชันแบ่งข้อมูลเป็นครึ่งๆ (Divide) แล้วส่งไปผสาน (Conquer)
    static void mergeSortHelper(std::vector<ProductSales>& arr, int left, int right) {
        if (left < right) { // เงื่อนไขหยุดเมื่อเหลือข้อมูลแค่ 1 ชิ้น
            int mid = left + (right - left) / 2; // คำนวณตำแหน่งจุดกลาง

            mergeSortHelper(arr, left, mid);      // สั่ง Merge Sort ข้อมูลครึ่งซ้าย
            mergeSortHelper(arr, mid + 1, right);  // สั่ง Merge Sort ข้อมูลครึ่งขวา
            merge(arr, left, mid, right);         // ผสานข้อมูลทั้งสองฝั่งเข้าด้วยกัน
        }
    }
public:
    // ฟังก์ชันหลักสำหรับเรียกใช้งาน Merge Sort
    static void sort(std::vector<ProductSales>& products) {
        if (!products.empty()) { // ตรวจสอบว่ามีข้อมูลใน Vector หรือไม่
            mergeSortHelper(products, 0, static_cast<int>(products.size()) - 1); // เริ่มเรียงตั้งแต่ดัชนี 0 ถึง N-1
        }
    }
// ⭐⭐⭐ ตัดเอาเฉพาะสินค้า Top-K อันดับแรกออกมาใช้งาน 
static std::vector<ProductSales> getTopK(const std::vector<ProductSales>& sorted_products, int k) {
        if (k <= 0) return {};
        std::vector<ProductSales> top_k;
        int limit = std::min(k, (int)sorted_products.size());
        top_k.reserve(limit);
        for (int i = 0; i < limit; i++) {
            top_k.push_back(sorted_products[i]);
        }
        return top_k;
    }
};

#endif // MERGE_SORT_HPP // สิ้นสุด Header Guard
