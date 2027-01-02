#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>
#include "types.hpp"
#include "hash_table.hpp"
#include "merge_sort.hpp"
#include "min_heap.hpp"
#include "csv_loader_stage2.hpp"
int main(int argc, char* argv[]) {
    try {
        const std::string filename = argc > 1 ? argv[1] : "data/transactions_net.csv";
        int k = 10;
        if (argc > 2) {
            std::size_t parsed = 0;
            std::string value = argv[2];
            k = std::stoi(value, &parsed);
            if (k < 0 || parsed != value.size())
                throw std::runtime_error("K must be a nonnegative integer");
        }
        auto transactions = g11::loadCSV(filename);
        std::cout << "Transaction rows (N): " << transactions.size() << '\n';
        SalesAggregator aggregator;
        long long total = 0;
        for (const auto& tx : transactions) {
            aggregator.processTransaction(tx);
            total += tx.quantity;
        }
        auto products = aggregator.getAggregatedProducts();
        std::cout << "Unique products (U): " << products.size() << '\n';
        // Products with no positive net units must not appear in a best-selling ranking.
        products.erase(std::remove_if(products.begin(), products.end(),
            [](const ProductSales& p) { return p.total_sales <= 0; }), products.end());
        std::cout << "Rankable positive products: " << products.size() << '\n';
        std::cout << "Total signed units: " << total << '\n';
        std::cout << "K: " << k << "\n\n";
        auto sorted = products;
        MergeSorter::sort(sorted);
        auto topA = MergeSorter::getTopK(sorted, k);
        auto topB = TopKSelector::selectTopK(products, k);
        bool match = (topA.size() == topB.size());
        std::cout << "Rank | Merge Sort | Min Heap\n";
        for (std::size_t i = 0; i < std::min(topA.size(), topB.size()); ++i) {
            std::cout << i + 1 << " | "
                      << topA[i].product_id << " (" << topA[i].total_sales << ") | "
                      << topB[i].product_id << " (" << topB[i].total_sales << ")\n";
            if (topA[i].product_id != topB[i].product_id ||
                topA[i].total_sales != topB[i].total_sales) match = false;
        }
        std::cout << "\nResult: " << (match ? "MATCH" : "MISMATCH") << '\n';
        return match ? 0 : 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 2;
    }
}
