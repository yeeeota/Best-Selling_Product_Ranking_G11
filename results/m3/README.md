# Recorded benchmark results — M3, 2 January 2027

These three CSV files are the original results received from M3's Windows machine.
They are intentionally stored in results/m3/ so fresh benchmark runs only write
to the repository root. All file contents are unchanged from that run.

- benchmark_results.csv — 24 median timing comparisons, all comparable=YES
- benchmark_checks.csv — 24 real cases and 9 edge cases, all PASS
- benchmark_trials.csv — 744 pairs of measured ranking times; Hash samples
  are repeated for each K (124 distinct measured Hash timings)
- verify.py — recomputes medians/speedups from raw times and verifies the recorded status

Environment from M3's screenshot: Windows PowerShell, g++ 15.2.0,
-std=c++17 -O2, seed 2031, 3 warmups, 31 measured trials per case.
CPU, RAM, Windows version: not recorded in the supplied evidence; add from the actual PC.

Header versions at the time of the successful tie-breaking fix:
- types.hpp: dfb978e89c27ce9267ad700427a4c9ecbf60ee08
- hash_table.hpp: 61c1221548c815ba214a5c56df89457d76ba19ec
- merge_sort.hpp: 771ba66362025cb35761beed0c2ca933afbc23eb (merged PR #1)
- min_heap.hpp: 75456425cca9fd8f869ae6a14e88ac3e5736dc0e

Repository main checked on 2 January 2027 during the final handoff:
hash_table.hpp (885eb7fe5a2cdefaa25169e76d845d1af89f2e91) and merge_sort.hpp
(f655433b06598d0bd0ee52fb5871c8178f3eccec) differ only in comments/whitespace
from the previously inspected versions; other two blobs are unchanged.
Successful compatibility re-test against this main used a separate machine,
and does not replace the recorded M3 timings. User-local header bytes at the time
of measurement were not captured, so the listed older blobs document
the inspected repository versions associated with the run.

Data SHA-256: 04d024344dc21b947ecb2d639ec973e41db6b9664ee587e39112ed63eac5d224
Benchmark source SHA-256: 85206769df023b8a5e7eead350ef0a91d61db9d8c198b2420b4560c84a6409cc

From the repository root:
```powershell
python results/m3/verify.py results/m3
```
