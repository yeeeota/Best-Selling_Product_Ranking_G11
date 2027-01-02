// G11 M3 Stage 3 - compare the group's actual ranking algorithms.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <utility>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>
#include "types.hpp"
#include "hash_table.hpp"
#include "merge_sort.hpp"
#include "min_heap.hpp"
#include "csv_loader_stage2.hpp"

using Clock = std::chrono::steady_clock;
using Products = std::vector<ProductSales>;
using Transactions = std::vector<Transaction>;
constexpr int WARMUP = 3;
constexpr int REPEATS = 31;
constexpr unsigned SEED = 2031;
volatile std::uint64_t resultSink = 0;

double microseconds(Clock::time_point a, Clock::time_point b) {
    return std::chrono::duration<double, std::micro>(b - a).count();
}
double median(std::vector<double> v) {
    std::sort(v.begin(), v.end());
    return v[v.size() / 2]; // REPEATS is odd.
}
void keepPositive(Products& p) {
    p.erase(std::remove_if(p.begin(), p.end(), [](const ProductSales& x) {
        return x.total_sales <= 0;
    }), p.end());
}
Products aggregate(const Transactions& tx, std::size_t n) {
    SalesAggregator a;
    for (std::size_t i = 0; i < n; ++i) a.processTransaction(tx[i]);
    return a.getAggregatedProducts();
}
bool better(const ProductSales& a, const ProductSales& b) {
    if (a.total_sales != b.total_sales) return a.total_sales > b.total_sales;
    return a.product_id < b.product_id;
}
// Reference only: independent counts using an ordered map; std::sort is
// allowed here only for verification, never for the timed implementations.
Products reference(const Transactions& tx, std::size_t n) {
    std::map<std::string, long long> counts;
    for (std::size_t i = 0; i < n; ++i)
        counts[tx[i].product_id] += tx[i].quantity;
    Products out;
    for (const auto& entry : counts) {
        if (entry.second < std::numeric_limits<int>::min() ||
            entry.second > std::numeric_limits<int>::max())
            throw std::runtime_error("Product total outside int range");
        out.push_back({entry.first, "", static_cast<int>(entry.second)});
    }
    std::sort(out.begin(), out.end(), better);
    return out;
}
bool exact(const Products& a, const Products& b) {
    if (a.size() != b.size()) return false;
    for (std::size_t i = 0; i < a.size(); ++i)
        if (a[i].product_id != b[i].product_id ||
            a[i].total_sales != b[i].total_sales) return false;
    return true;
}
bool sameScores(const Products& a, const Products& b) {
    if (a.size() != b.size()) return false;
    for (std::size_t i = 0; i < a.size(); ++i)
        if (a[i].total_sales != b[i].total_sales) return false;
    return true;
}
Products expectedTop(const Products& p, int k) {
    return Products(p.begin(), p.begin() + std::min<std::size_t>(p.size(), k));
}
std::string verdict(const Products& actual, const Products& expected) {
    if (exact(actual, expected)) return "PASS";
    if (sameScores(actual, expected)) return "ID_MISMATCH";
    return "FAIL";
}
struct Trial {
    double us;
    Products result;
};
Trial mergeTrial(const Products& input, int k) {
    // Fresh unsorted working copy prepared outside the timer.
    auto work = input;
    const auto start = Clock::now();
    MergeSorter::sort(work);
    auto top = MergeSorter::getTopK(work, k);
    const auto end = Clock::now();
    return {microseconds(start, end), std::move(top)};
}
Trial heapTrial(const Products& input, int k) {
    const auto start = Clock::now();
    auto top = TopKSelector::selectTopK(input, k);
    const auto end = Clock::now();
    return {microseconds(start, end), std::move(top)};
}
void observe(const Products& p) {
    // Consume results outside timing, so the compiler cannot discard work.
    resultSink += p.size();
    for (const auto& x : p)
        resultSink += static_cast<std::uint64_t>(x.total_sales) + x.product_id.size();
}
void require(bool condition, const std::string& msg) {
    if (!condition) throw std::runtime_error(msg);
}
void checkEdge(std::ostream& out, const std::string& name,
               const Products& input, int k) {
    auto ref = input;
    std::sort(ref.begin(), ref.end(), better);
    const auto want = expectedTop(ref, k);
    const auto a = mergeTrial(input, k).result;
    const auto b = heapTrial(input, k).result;
    out << "EDGE," << name << ",0," << input.size() << ',' << k
        << ',' << verdict(a, want) << ',' << verdict(b, want) << '\n';
    std::cout << "  " << name << ": A=" << verdict(a,want)
              << " B=" << verdict(b,want) << '\n';
}
int main(int argc, char** argv) {
    try {
        const std::string file = argc > 1 ? argv[1] : "data/transactions_net.csv";
        const auto loadStart = Clock::now();
        auto tx = g11::loadCSV(file);
        const auto loadEnd = Clock::now();
        require(!tx.empty(), "CSV has no transactions");
        long long total = 0, totalAbs = 0;
        for (const auto& t : tx) {
            total += t.quantity;
            totalAbs += std::llabs(static_cast<long long>(t.quantity));
        }
        require(totalAbs <= std::numeric_limits<int>::max(),
                "Data too large for current int aggregation");
        std::cout << "G11 M3 | Preliminary performance benchmark\n"
                  << "CSV: " << file << "\n"
                  << "Rows: " << tx.size() << " | Signed units: " << total << "\n"
                  << "CSV load (ms, not ranked): "
                  << std::fixed << std::setprecision(3) << microseconds(loadStart,loadEnd)/1000 << "\n"
                  << "Seed: " << SEED << " | Warmups: " << WARMUP
                  << " | Measured trials: " << REPEATS << "\n";
#ifdef __VERSION__
        std::cout << "Compiler: " << __VERSION__ << "\n";
#endif
        std::ofstream report("benchmark_results.csv");
        std::ofstream checks("benchmark_checks.csv");
        std::ofstream raw("benchmark_trials.csv");
        require(report.good() && checks.good() && raw.good(), "Cannot write benchmark CSV files");
        report << "N,U_all,U_positive,K_requested,K_effective,hash_median_us,"
                  "merge_median_us,heap_median_us,merge_status,heap_status,comparable,"
                  "merge_over_heap\n";
        raw << "N,U_positive,K_requested,trial,hash_us,merge_us,heap_us\n";
        checks << "kind,case,N,U_positive,K,merge_status,heap_status\n";
        report << std::fixed << std::setprecision(6);
        raw << std::fixed << std::setprecision(6);
        std::cout << "\nEdge cases (no timing claim):\n";
        checkEdge(checks, "empty", {}, 10);
        checkEdge(checks, "K_zero", {{"A","A",7}}, 0);
        checkEdge(checks, "K_above_U", {{"A","A",7},{"B","B",4}}, 10);
        checkEdge(checks, "ties_K_1", {{"B","B",7},{"A","A",7}}, 1);
        checkEdge(checks, "ties_all", {{"C","C",7},{"B","B",7},{"A","A",7}}, 3);
        // Deterministic random row prefixes on this C++ implementation.
        // Same prefix for both methods, not a claim about a time window.
        std::mt19937 gen(SEED);
        std::shuffle(tx.begin(), tx.end(), gen);
        std::vector<std::size_t> sizes{
            std::min<std::size_t>(1000,tx.size()), std::min<std::size_t>(10000,tx.size()),
            std::min<std::size_t>(100000,tx.size()), tx.size()
        };
        std::sort(sizes.begin(), sizes.end());
        sizes.erase(std::unique(sizes.begin(),sizes.end()),sizes.end());
        std::size_t comparable = 0, cases = 0;
        for (const auto n : sizes) {
            const auto expectedAll = reference(tx,n);
            auto input = aggregate(tx,n);
            const auto uAll = input.size();
            auto copyForCheck = input;
            std::sort(copyForCheck.begin(),copyForCheck.end(),better);
            require(exact(copyForCheck,expectedAll),"Hash totals differ from independent reference for N="+std::to_string(n));
            keepPositive(input);
            auto ref = expectedAll;
            keepPositive(ref);
            const int u = static_cast<int>(input.size());
            std::vector<double> hashTimes;
            for (int i = -WARMUP; i < REPEATS; ++i) {
                const auto start = Clock::now();
                auto p = aggregate(tx,n);
                keepPositive(p);
                const auto end = Clock::now();
                if (i >= 0) hashTimes.push_back(microseconds(start,end));
                observe(p);
            }
            const double hashMed = median(hashTimes);
            std::vector<int> ks{1,10,50,100,500,u};
            std::sort(ks.begin(),ks.end());
            ks.erase(std::unique(ks.begin(),ks.end()),ks.end());
            std::cout << "\nN=" << n << " | U(all)=" << uAll << " | U(positive)="
                      << u << " | Hash median(us)=" << hashMed << "\n"
                      << "K     Merge(us)     Heap(us)   A              B              Ratio\n";
            for (const auto k : ks) {
                const auto want = expectedTop(ref,k);
                std::vector<double> aTimes,bTimes;
                std::string aStatus="PASS", bStatus="PASS";
                auto updateStatus = [](std::string& status,const std::string& next) {
                    if (next == "FAIL" || (next == "ID_MISMATCH" && status == "PASS"))
                        status = next;
                };
                for (int i = -WARMUP; i < REPEATS; ++i) {
                    Trial a{},b{};
                    // Alternate method execution order to reduce order bias.
                    if (i % 2 == 0) {
                        a=mergeTrial(input,k); b=heapTrial(input,k);
                    } else {
                        b=heapTrial(input,k); a=mergeTrial(input,k);
                    }
                    updateStatus(aStatus,verdict(a.result,want));
                    updateStatus(bStatus,verdict(b.result,want));
                    observe(a.result); observe(b.result);
                    if(i >= 0) {
                        aTimes.push_back(a.us); bTimes.push_back(b.us);
                        raw << n << ',' << u << ',' << k << ',' << i+1 << ','
                            << hashTimes[i] << ',' << a.us << ',' << b.us << '\n';
                    }
                }
                const double aMed=median(aTimes), bMed=median(bTimes);
                const bool ok=aStatus=="PASS" && bStatus=="PASS" && bMed>0 && aMed>0;
                ++cases;
                if (ok) ++comparable;
                report << n << ',' << uAll << ',' << u << ',' << k << ','
                       << std::min(k,u) << ',' << hashMed << ',' << aMed << ',' << bMed << ','
                       << aStatus << ',' << bStatus << ',' << (ok?"YES":"NO") << ',';
                if (ok) report << aMed/bMed;
                report << '\n';
                checks << "REAL,top_k," << n << ',' << u << ',' << k << ',' << aStatus << ',' << bStatus << '\n';
                std::cout << std::left << std::setw(6) << k << std::setw(14) << aMed
                          << std::setw(11) << bMed << std::setw(15) << aStatus
                          << std::setw(15) << bStatus;
                if (ok) std::cout << aMed/bMed << "x";
                else std::cout << "N/A";
                std::cout << '\n';
            }
            checkEdge(checks,"real_K_above_U_N_"+std::to_string(n),input,u+10);
        }
        report.flush(); checks.flush(); raw.flush();
        require(report.good()&&checks.good()&&raw.good(),"Error writing CSV output");
        std::cout << "\nComparable timed cases: " << comparable << "/" << cases
                  << "\nID_MISMATCH = identical ranked scores, but product IDs/order differ.\n"
                  << "Only comparable rows may be used for speedup conclusions.\n"
                  << "Saved: benchmark_results.csv, benchmark_checks.csv, benchmark_trials.csv\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 2;
    }
}
