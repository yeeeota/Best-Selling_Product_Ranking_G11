#ifndef MIN_HEAP_HPP
#define MIN_HEAP_HPP

#include <vector>
#include <algorithm>
#include "types.hpp" // ดึง struct ProductSales จากไฟล์ของ M1

// คลาส Binary Min Heap ขนาด K 
class MinHeap {
private:
    std::vector<ProductSales> heap;

    // ฟังก์ชันช่วยเปรียบเทียบ: คืนค่า true ถ้า a "แย่กว่า" b (ควรอยู่ใกล้ Root เพื่อรอถูกดีดออก)
    // ยอดขายน้อยกว่าถือว่าแย่กว่า แต่ถ้ายอดขายเท่ากัน ให้รหัสสินค้ามากกว่าอยู่ใกล้ Root (รหัสน้อยชนะ)
    static bool isWorse(const ProductSales& a, const ProductSales& b) {
        if (a.total_sales != b.total_sales) {
            return a.total_sales < b.total_sales;
        }
        return a.product_id > b.product_id;
    }

    // ดันตัวที่เพิ่งใส่ขึ้นไปข้างบน ถ้าค่าน้อยกว่าพ่อ
    void heapifyUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (isWorse(heap[i], heap[parent])) {
                std::swap(heap[i], heap[parent]);
                i = parent;
            } else {
                break;
            }
        }
    }

    // จมตัวที่อยู่บนสุดลงข้างล่าง ถ้าค่ามากกว่าลูก
    void heapifyDown(int i) {
        int n = static_cast<int>(heap.size());
        while (true) {
            int smallest = i;
            int left = 2 * i + 1;
            int right = 2 * i + 2;

            if (left < n && isWorse(heap[left], heap[smallest])) {
                smallest = left;
            }
            if (right < n && isWorse(heap[right], heap[smallest])) {
                smallest = right;
            }

            if (smallest != i) {
                std::swap(heap[i], heap[smallest]);
                i = smallest;
            } else {
                break;
            }
        }
    }

public:
    // เพิ่มสินค้าเข้า Heap
    void push(const ProductSales& p) {
        heap.push_back(p);
        heapifyUp(static_cast<int>(heap.size()) - 1);
    }

    // ลบตัวบนสุด (ยอดขายน้อยสุดในกลุ่ม) ออกจาก Heap
    void pop() {
        if (heap.empty()) return;
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) {
            heapifyDown(0);
        }
    }

    // ดูข้อมูลตัวบนสุด (Root)
    const ProductSales& top() const {
        return heap[0];
    }

    int size() const {
        return static_cast<int>(heap.size());
    }

    bool empty() const {
        return heap.empty();
    }
};

// ===== Approach B: ฟังก์ชันคัดเลือกสินค้าขายดี K อันดับแรก =====
class TopKSelector {
public:
    static std::vector<ProductSales> selectTopK(const std::vector<ProductSales>& products, int k) {
        if (k <= 0 || products.empty()) {
            return {};
        }

        MinHeap mh;
        for (const auto& p : products) {
            if (mh.size() < k) {
                mh.push(p);
            } else if (p.total_sales > mh.top().total_sales ||
                      (p.total_sales == mh.top().total_sales && p.product_id < mh.top().product_id)) {
                mh.pop();   // เตะตัวน้อยสุดใน Top-K ออก
                mh.push(p); // ใส่ตัวใหม่ที่ขายดีกว่าเข้าไปแทน
            }
        }

        // ดึงออกจาก MinHeap (จะได้เรียงจากน้อยไปมาก)
        std::vector<ProductSales> result;
        result.reserve(mh.size());
        while (!mh.empty()) {
            result.push_back(mh.top());
            mh.pop();
        }

        // กลับด้านให้เป็นมากไปน้อย (อันดับ 1 -> อันดับ K)
        std::reverse(result.begin(), result.end());
        return result;
    }
};

#endif // MIN_HEAP_HPP