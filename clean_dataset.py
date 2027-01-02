"""G11 M3, Stage 2: reproducible preparation of UCI Online Retail.

Modes: gross positive paid merchandise units or net signed paid merchandise units.
Keep transaction line items; M1 performs product aggregation.
"""
import argparse
import csv
import hashlib
import json
import math
from collections import Counter
from pathlib import Path

from openpyxl import load_workbook

HEADER = ("InvoiceNo", "StockCode", "Description", "Quantity", "InvoiceDate",
          "UnitPrice", "CustomerID", "Country")
OUTPUT_HEADER = ("transaction_id", "product_id", "product_name", "quantity")
NON_PRODUCT_CODES = {
    "POST", "DOT", "C2", "M", "BANK CHARGES", "AMAZONFEE", "S"
}
INT_MAX = 2_147_483_647

def string_id(value):
    if value is None:
        return ""
    if isinstance(value, float) and value.is_integer():
        return str(int(value))
    return str(value).strip()

def real_number(value):
    return isinstance(value, (int, float)) and not isinstance(value, bool) and math.isfinite(value)

def sha256(path):
    digest = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()

def clean(source, output, report, mode='gross'):
    if output.resolve() == source.resolve() or report.resolve() in (source.resolve(), output.resolve()):
        raise ValueError("Source and output paths must be different.")
    output.parent.mkdir(parents=True, exist_ok=True)
    report.parent.mkdir(parents=True, exist_ok=True)
    if mode not in ("gross", "net"):
        raise ValueError("Invalid mode")
    workbook = load_workbook(source, read_only=True, data_only=True)
    seen_rows = set()
    counts = Counter()
    excluded_codes = Counter()
    excluded_prefixes = Counter()
    signed_counts = Counter()
    quantity_key = "nonpositive_or_invalid_quantity" if mode == "gross" else "zero_or_invalid_quantity"
    products = Counter()
    invoices = set()
    names = {}
    # Write a temporary CSV first, so an error cannot replace a previous valid CSV.
    temp = output.with_suffix(output.suffix + ".tmp")
    try:
        sheet = workbook["Online Retail"]
        rows = sheet.iter_rows(values_only=True)
        if tuple(next(rows)) != HEADER:
            raise ValueError("Unexpected source header: expected the UCI Online Retail worksheet.")
        with temp.open("w", newline="", encoding="utf-8") as f:
            writer = csv.writer(f)
            writer.writerow(OUTPUT_HEADER)
            for row in rows:
                counts["raw_rows"] += 1
                if counts["raw_rows"] % 100_000 == 0:
                    print(f"Processed {counts['raw_rows']:,} raw rows", flush=True)

                # Rule 1: only exact duplicates across all eight original fields.
                # Assumption: they are duplicated records, not separate purchases.
                if row in seen_rows:
                    counts["exact_duplicates"] += 1
                    continue
                seen_rows.add(row)
                invoice, stock, desc, quantity, _, unit_price, *_ = row
                invoice, stock = string_id(invoice), string_id(stock)
                desc = str(desc).strip() if desc is not None else ""

                # Rule 2: C = cancellation; A = accounting adjustments in this dataset.
                if invoice.upper().startswith(("C", "A") if mode == "gross" else ("A",)):
                    counts["cancel_or_adjust_invoice"] += 1
                    excluded_prefixes[invoice[0].upper()] += 1
                    continue

                # Rules 3-4: only positive whole-unit purchases with a positive price.
                if not real_number(quantity) or quantity == 0 or (mode == "gross" and quantity < 0):
                    counts[quantity_key] += 1
                    continue
                if quantity != int(quantity) or abs(quantity) > INT_MAX:
                    counts["fractional_or_overflow_quantity"] += 1
                    continue
                if not real_number(unit_price) or unit_price <= 0:
                    counts["nonpositive_or_invalid_price"] += 1
                    continue

                # Rule 5: all fields required by Transaction must be present.
                if not invoice or not stock or not desc:
                    counts["missing_required_fields"] += 1
                    continue

                # Rule 6: exclude identifiable non-merchandise charges, samples, vouchers.
                # Keep unusual codes if they name genuine merchandise.
                normalized = stock.upper()
                if normalized in NON_PRODUCT_CODES or normalized.startswith("GIFT_"):
                    counts["non_product_or_voucher"] += 1
                    excluded_codes[normalized] += 1
                    continue

                quantity = int(quantity)
                writer.writerow((invoice, stock, desc, quantity))
                counts["clean_rows"] += 1
                signed_counts["positive_rows" if quantity > 0 else "negative_rows"] += 1
                signed_counts["positive_units" if quantity > 0 else "negative_units"] += abs(quantity)
                products[stock] += quantity
                invoices.add(invoice)
                names.setdefault(stock, desc)

        lost = sum(v for k, v in counts.items() if k not in ("raw_rows", "clean_rows"))
        assert counts["raw_rows"] == lost + counts["clean_rows"]
        if products and max(abs(v) for v in products.values()) > INT_MAX:
            raise OverflowError("A product total exceeds the int total_sales field of M1.")
        if not counts["clean_rows"]:
            raise ValueError("No valid data rows after cleaning.")
        top = sorted(((pid, qty) for pid, qty in products.items() if qty > 0), key=lambda x: (-x[1], x[0]))[:10]
        temp.replace(output)
    finally:
        workbook.close()
        if temp.exists():
            temp.unlink()

    stages = [
        ("Raw source", 0),
        ("Exact duplicates", counts["exact_duplicates"]),
        ("C/A invoice prefixes" if mode == "gross" else "A invoice prefixes (accounting adjustments)", counts["cancel_or_adjust_invoice"]),
        ("Invalid/nonpositive quantity" if mode == "gross" else "Invalid/zero quantity", counts[quantity_key]),
        ("Fractional/overflow quantity", counts["fractional_or_overflow_quantity"]),
        ("Invalid/nonpositive unit price", counts["nonpositive_or_invalid_price"]),
        ("Missing required fields", counts["missing_required_fields"]),
        ("Non-product charges, samples and vouchers", counts["non_product_or_voucher"]),
    ]
    remaining = counts["raw_rows"]
    funnel = []
    for label, removed in stages:
        remaining -= removed
        funnel.append({"step": label, "removed": removed, "remaining": remaining})
    assert remaining == counts["clean_rows"]
    summary = {
        "source": "UCI Online Retail, Chen (2015), DOI 10.24432/C5BW33, CC BY 4.0",
        "source_sha256": sha256(source),
        "output_sha256": sha256(output),
        "mode": mode,
        "metric": "Gross positive paid merchandise units before subtracting returned or cancelled units" if mode == "gross" else "Net recorded paid merchandise units: sum signed quantities in the dataset period; rank only products with positive net units",
        "assumption_exact_duplicates": "Exact duplicates across all eight fields are treated as duplicate records; this may remove legitimate identical lines.",
        "preserved_granularity": "Original purchase line; no aggregation by product or invoice performed",
        "funnel": funnel,
        "counts": {k: counts[k] for k in ["raw_rows", "exact_duplicates", "cancel_or_adjust_invoice", quantity_key, "fractional_or_overflow_quantity", "nonpositive_or_invalid_price", "missing_required_fields", "non_product_or_voucher", "clean_rows"]},
        "excluded_invoice_prefixes": dict(sorted(excluded_prefixes.items())),
        "excluded_non_product_codes": dict(sorted(excluded_codes.items())),
        "unique_invoices": len(invoices),
        "unique_products": len(products),
        "rankable_positive_products": sum(v > 0 for v in products.values()),
        "signed_quantity_summary": dict(signed_counts),
        "total_quantity": sum(products.values()),
        "max_product_quantity": max(products.values(), default=0),
        "reference_top10": [{"product_id": pid, "product_name": names[pid], "total_sales": qty} for pid, qty in top],
    }
    report.write_text(json.dumps(summary, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    print(f"Done: {counts['clean_rows']:,} clean rows; {len(products):,} unique products; {sum(products.values()):,} units.")
    return summary

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path, help="Original Online Retail Excel file")
    parser.add_argument("--mode", choices=("gross", "net"), default="gross")
    parser.add_argument("--output", type=Path)
    parser.add_argument("--report", type=Path)
    args = parser.parse_args()
    clean(args.source, args.output or Path("data/transactions_clean.csv" if args.mode == "gross" else "data/transactions_net.csv"), args.report or Path("cleaning_summary.json" if args.mode == "gross" else "cleaning_summary_net.json"), args.mode)
