# M3 — Dataset, integration and benchmark (G11)

งานส่วน M3 ของ ENG23-2031: Best-selling Product Ranking (Top-K Trending System)

## เริ่มใช้งาน
ไฟล์นี้เป็นส่วนเสริมของ Repository กลุ่ม ให้เก็บ Header ของ M1/M2 ใน root ตามโครงสร้างปัจจุบัน
(`types.hpp`, `hash_table.hpp`, `merge_sort.hpp`, `min_heap.hpp`)
เปิด VS Code Terminal ที่ root ของ Repository แล้ว Compile แยกโปรแกรมตามคำสั่งด้านล่าง
ไม่ต้อง Compile ไฟล์ .cpp ทุกไฟล์พร้อมกัน เพราะแต่ละ demo/test มี main ของตนเอง

### ทดสอบตัวอย่าง 10 แถว
```powershell
g++ -std=c++17 -O2 demo_m3_stage2.cpp -o demo_m3_stage2.exe
.\demo_m3_stage2.exe data/transactions_sample10.csv 3
```
คาดหวัง N=10, U=6, ผล Top 3 = 85123A (76), 84879 (48), 22727 (28), Result: MATCH

### ทดสอบข้อมูลจริง
```powershell
.\demo_m3_stage2.exe data/transactions_net.csv 10
```
คาดหวัง N=531301, รหัสไม่ซ้ำทั้งหมด 3924, รหัสที่จัดอันดับได้ 3896,
ยอดรวมสุทธิ 5290160 หน่วย และ Result: MATCH
อันดับแรกคือ 22197 (56427 หน่วย) ดูผลอ้างอิง Top 10 ใน data/cleaning_summary_net.json

### จับเวลา
```powershell
g++ -std=c++17 -O2 benchmark_m3.cpp -o benchmark_m3.exe
.\benchmark_m3.exe data/transactions_net.csv
```
คาดหวัง Comparable timed cases: 24/24 และ Edge Cases ทั้งหมด PASS
โปรแกรมสร้าง CSV 3 ไฟล์ใน root และแสดงข้อความ Preliminary performance benchmark
ซึ่งเป็นหัวข้อจากโค้ดที่ใช้วัดจริง ไม่ได้บอกว่าผลตรวจสอบล้มเหลว
ผลเวลาบนเครื่องอื่นจะต่างกัน หากต้องการเก็บเวลารอบใหม่ให้ตั้งชื่อหรือย้ายไฟล์ก่อนรันซ้ำ
ผลจริงที่วัดบนเครื่อง M3 และใช้เขียนรายงานอยู่ใน results/m3/ แยกจากผลรันใหม่

### ตรวจผลที่บันทึกไว้ซ้ำ
ต้องมี Python 3.9 ขึ้นไป โดยไม่ต้องลง package เพิ่ม
```powershell
python results/m3/verify.py results/m3
```
ตรวจ CSV ทั้งสามไฟล์: 24 กรณี, 9 edge cases, 744 คู่การวัด, มัธยฐานและอัตราเร่ง
หากใช้ผลรันใหม่ที่ root ให้เรียก `python results/m3/verify.py .`
(สคริปต์นี้ออกแบบให้ตรวจการทดลองเต็มชุด 4 ขนาดข้อมูล)

## ข้อมูลและตัวชี้วัด
โปรเจกต์จัดอันดับตามจำนวนชิ้นสุทธิที่บันทึกในประวัติการซื้อ (net recorded units)
ใช้ Quantity ที่มีเครื่องหมายจาก CSV หลังทำความสะอาด บวกยอดซื้อ หักยอดคืน/ยกเลิก
ผลรวมต่อรหัสต้องเป็นบวกจึงจะนำมาจัดอันดับ หากยอดสุทธิเท่ากันให้เรียง product_id จากน้อยไปมาก
เทียบรหัสเป็น string ไม่แปลงเป็นตัวเลข ไม่จัดอันดับตามรายได้หรือสนใจสถานะจัดส่งจริง
แหล่งที่มา วิธีทำความสะอาด สมมติฐานและสัญญาอนุญาตอยู่ใน [data/README.md](data/README.md)
ไฟล์ Net ฉบับเต็มพร้อมใช้งานแล้ว จึงไม่ต้องใช้ไฟล์ Excel ต้นฉบับหรือ Python เพื่อรัน C++

## วิธีเชื่อมกับโปรแกรม M4
ใช้ `g11::loadCSV(filename)` จาก `csv_loader_stage2.hpp` เพื่ออ่าน std::vector<Transaction>
ที่รองรับ quantity ติดลบ (คืนหรือยกเลิก) แล้วเรียก `SalesAggregator::processTransaction(tx)`
สำหรับทุกรายการ ดึงผลด้วย `getAggregatedProducts()` กรอง total_sales <= 0
และใช้ vector เดียวกันเป็นข้อมูลตั้งต้นให้ทั้งสองวิธี ตัวอย่าง:

```cpp
auto transactions = g11::loadCSV("data/transactions_net.csv");
SalesAggregator aggregator;
for (const auto& tx : transactions) aggregator.processTransaction(tx);
auto products = aggregator.getAggregatedProducts();
products.erase(std::remove_if(products.begin(), products.end(),
    [](const ProductSales& p) { return p.total_sales <= 0; }),
    products.end());

int k = 10; // รับจาก UI เป็น nonnegative integer
auto sorted = products;
MergeSorter::sort(sorted);
auto topA = MergeSorter::getTopK(sorted, k);
auto topB = TopKSelector::selectTopK(products, k);
```
ต้อง include algorithm, types.hpp, hash_table.hpp, merge_sort.hpp, min_heap.hpp
และ csv_loader_stage2.hpp ตามตัวอย่างที่ Compile ได้จริงใน demo_m3_stage2.cpp
ProductSales ใช้ product_id, product_name, total_sales สำหรับแสดงผล
กรณี K เกินจำนวนสินค้าที่จัดอันดับได้ ให้แสดงเท่าที่มี
โปรแกรม demo แสดงรหัสและยอดเพื่อให้ตรวจผล A/B ได้ง่าย ส่วน GUI เป็นงานของ M4

## การทดลองที่บันทึกในรายงาน
- N = 1,000 / 10,000 / 100,000 / 531,301 แถว (prefix หลังสุ่มครั้งเดียวด้วย seed 2031)
- K = 1 / 10 / 50 / 100 / 500 / U ที่มียอดสุทธิบวก
- 3 warm-up, 31 รอบจริงต่อกรณี, สลับลำดับ A/B
- ค่ามัธยฐาน µs, วัด Hash แยกจาก ranking; การจับเวลา Merge Sort ไม่รวมการเตรียมสำเนาเวกเตอร์ตั้งต้น
- ทั้งสองวิธีตรงกับคำตอบอ้างอิงครบ 24 กรณี และผ่าน edge cases 9 ข้อ
- K=10 ในข้อมูลทั้งหมด: Merge Sort 3,188.1 µs, Min Heap 26.5 µs (120.31x เฉพาะ ranking)
- ผลใน results/m3 มาจากเครื่อง M3 ครั้งที่ใช้ g++ 15.2.0 -std=c++17 -O2
  ต้องเติม CPU, RAM และรุ่น Windows จริงในรายงาน ไม่ควรสันนิษฐาน
- การวัดใช้ข้อมูลสุ่มชุดเดียวและเครื่องเดียว ไม่ได้วัด RAM จริงหรือเวลารวม end-to-end แยกตามสองวิธี

อ่าน [results/m3/README.md](results/m3/README.md) สำหรับหลักฐานและเวอร์ชันที่เกี่ยวข้อง
