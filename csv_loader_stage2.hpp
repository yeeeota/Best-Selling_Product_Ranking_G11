#ifndef G11_CSV_LOADER_STAGE2_HPP
#define G11_CSV_LOADER_STAGE2_HPP
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "types.hpp"
namespace g11 {
inline bool readCsvRecord(std::istream& in, std::vector<std::string>& fields) {
    fields.clear();
    std::string field;
    bool quoted = false;
    bool closedQuote = false;
    bool readAnything = false;
    char c;
    while (in.get(c)) {
        readAnything = true;
        if (quoted) {
            if (c == '"') {
                if (in.peek() == '"') { in.get(c); field += '"'; }
                else { quoted = false; closedQuote = true; }
            } else { field += c; }
        } else if (c == ',' || c == '\n' || c == '\r') {
            fields.push_back(field);
            field.clear();
            closedQuote = false;
            if (c != ',') {
                if (c == '\r' && in.peek() == '\n') in.get(c);
                return true;
            }
        } else if (closedQuote) {
            throw std::runtime_error("Unexpected text after a quoted CSV field");
        } else if (c == '"') {
            if (!field.empty()) throw std::runtime_error("Quote inside unquoted CSV field");
            quoted = true;
        } else {
            field += c;
        }
    }
    if (quoted) throw std::runtime_error("Unclosed quoted CSV field");
    if (!readAnything) return false;
    fields.push_back(field);
    return true;
}
// Accept signed, nonzero quantities so returns/cancellations subtract from sales.
inline std::vector<Transaction> loadCSV(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) throw std::runtime_error("Cannot open CSV: " + filename);
    std::vector<std::string> fields;
    if (!readCsvRecord(file, fields)) throw std::runtime_error("Missing CSV header");
    if (!fields.empty() && fields[0].rfind("\xEF\xBB\xBF", 0) == 0) fields[0].erase(0, 3);
    const std::vector<std::string> expected{
        "transaction_id", "product_id", "product_name", "quantity"
    };
    if (fields != expected) throw std::runtime_error("Incorrect CSV header");
    std::vector<Transaction> transactions;
    std::size_t row = 1;
    while (readCsvRecord(file, fields)) {
        ++row;
        if (fields.size() == 1 && fields[0].empty()) continue;
        if (fields.size() != 4 || fields[0].empty() || fields[1].empty() || fields[2].empty())
            throw std::runtime_error("Invalid fields at record " + std::to_string(row));
        int quantity;
        try {
            std::size_t parsed = 0;
            quantity = std::stoi(fields[3], &parsed);
            if (parsed != fields[3].size() || quantity == 0)
                throw std::runtime_error("Invalid quantity");
        } catch (const std::exception&) {
            throw std::runtime_error("Invalid quantity at record " + std::to_string(row));
        }
        transactions.push_back({fields[0], fields[1], fields[2], quantity});
    }
    return transactions;
}
} // namespace g11
#endif
