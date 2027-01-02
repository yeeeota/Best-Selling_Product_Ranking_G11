# Online Retail — M3 dataset

## Attribution
Daqing Chen (2015), *Online Retail* [Dataset], UCI Machine Learning Repository.
DOI: https://doi.org/10.24432/C5BW33
Dataset page: https://archive.ics.uci.edu/dataset/352/online+retail
Source license: [Creative Commons Attribution 4.0 International](https://creativecommons.org/licenses/by/4.0/)

The CSV files in this directory are adapted extracts of the source workbook
(December 2010–December 2011). Credit to Daqing Chen and UCI. The adapted
dataset is provided under CC BY 4.0. The group's C++ code is separate.

## Contents
- transactions_net.csv: the full cleaned dataset used in the benchmark, 531,301 rows.
- transactions_sample10.csv: 10 example rows from the source, useful for a quick smoke test.
- cleaning_summary_net.json: filtering counts, source/output SHA-256 and independent reference Top 10.

Fields: transaction_id, product_id, product_name, quantity.
No CustomerID, country, price, or other original customer-related columns are retained.
Signed integer quantities are preserved for aggregation. Invoice IDs and product IDs are strings.

## Cleaning rules
The source has 541,909 rows. Remove exact duplicate rows (5,268); accounting
adjustment invoice prefix A (3); invalid/nonpositive unit price (2,510);
identified non-merchandise charges, samples, and vouchers (2,827).
Other required-field and integer-quantity checks removed no additional rows.
The resulting dataset contains 522,540 positive rows and 8,761 negative rows;
3,924 product IDs; 3,896 products with positive aggregated units; and 5,290,160 net units.
Treating identical rows as duplicates is an explicit assumption and can remove
legitimate identical purchases. Net units are based on records in the dataset period;
they are not proof of actual delivery. The cleaning process retains purchase-line
granularity, so Hash Table aggregation is part of the C++ implementation.

## Recreate locally (optional)
Download the original workbook from the UCI dataset page. Keep it outside Git.
From the repository root run:
```powershell
python -m pip install openpyxl
python clean_dataset.py "D:\path\Online Retail.xlsx" --mode net --output data/transactions_net.csv --report data/cleaning_summary_net.json
```
The script also supports gross mode for earlier experiments; the gross dataset
is omitted from the final repository because it was not used for the final benchmark.
