# The pivot that stays behind: an average-case analysis of libstdc++'s std::sort

Efe Deniz Bağlar, ORCID [0009-0004-4442-9770](https://orcid.org/0009-0004-4442-9770).
Paper, code and data. DOI: [10.5281/zenodo.24848057](https://doi.org/10.5281/zenodo.24848057)

libstdc++'s `std::sort` leaves the pivot of each partition step at the front of the left subarray instead of
moving it to its final place. On a random permutation the partition tree is still a multitype branching Markov
chain (the type of a subarray is the index of its maximum), and along right children the median of three
becomes the larger of two random keys. Hence the height of the partition tree without the depth limit is
(3.3691... + o(1)) ln n in probability, against 3.1926 ln n for textbook median of three; the depth limit
2⌊log₂ n⌋ is reached with probability tending to one, although at practical sizes the heapsort fallback is rare
(0.8% of random inputs at n = 10⁶). The expected number of comparisons is (30/17) n ln n + O(n), against
(12/7) n ln n + O(n) with the pivot in its final place (ratio 35/34). A patch that moves the pivot to its final
place (`patch/introsort-pivot.diff`) makes 4.6-4.9% fewer comparisons on random input at n = 10⁵ to 10⁶ and was
faster in 21 of 24 timing configurations (timed with an earlier form of the patch that makes the same
comparisons and swaps).

## Layout

```
paper/        paper.tex, paper.pdf (pdflatex, three passes, no BibTeX)
patch/        introsort-pivot.diff, the patch to libstdc++
code/         fetch_third_party.sh (downloads the third-party sources, generates three headers)
  sim/        simulations, exact recurrences, drivers (run_*.sh, run_depth_v2.py, replicate_v2.py) and analyses
  verify/     exact checks of the statements (verify.py, check_mid.py, ...), tree_enum.cpp, tree_rec.py
  sedgewick/  sedgewick_check.cpp (Sedgewick's 1977 closed forms in quad precision)
  patch/      tests of the patch (sort_patch_test.cpp, d1_equal_keys_check.cpp), make_sort_patch_copies.py
  checks_libs/ libc++ and MSVC STL (depth.cpp, cmp_check.cpp, constants.py), Bugzilla and libc++ helpers
data/         result files behind the tables (data/v2/: fixed-seed runs; data/checks_libs/: library checks;
              libstdcxx_testsuite.txt: testsuite results of the patch)
numbers/      NUMBERS.md (every number of the paper and its source), check_numbers.py,
              technical_note.tex (derivations of the analytic constants, cited by NUMBERS.md)
build.sh      compiles every program into bin/
```

## Build and check

Requirements: Linux on x86-64, g++ 13 with OpenMP and libquadmath, Python 3 with numpy, mpmath and sympy,
pdfTeX, curl and GNU patch. The results of the paper were produced with g++ 13.3.0 and Python 3.12.3 on Ubuntu
24.04 (AMD Ryzen 5 3600, 6 cores, 12 threads).

```
code/fetch_third_party.sh            # third-party sources into third_party/ (network; a few seconds)
./build.sh                           # every program into bin/ (about 20 s)
python3 numbers/check_numbers.py     # checks every number of the paper against its source: PASS
cd paper && pdflatex paper && pdflatex paper && pdflatex paper
```

`check_numbers.py` needs `third_party/` for one row (a comment in the MSVC STL source).

## Reproduce

From the repository root after `./build.sh`; 12 threads (`OMP_NUM_THREADS`) unless stated. The outputs are
already in `data/`. Every randomized program has its seed in its source; Section 12 of the paper lists the
program and base seed behind each table.

| result | command | time |
|---|---|---|
| Table 3 | `bin/realsort 1000000 20 > data/realsort_1e6.txt`; `bin/realsort_v2 1000000 20 data/v2/r1/realsort_v2_inputs.csv > data/v2/r1/realsort_v2.txt` | 30 s |
| Tables 4, 5, 6 | `code/sim/run_tables_4_5_6.sh`; more inputs for Table 4: `code/sim/run_cmpstat_cont.sh`; model of Table 4: `bin/rec 1000000`, `bin/rec_v2 1000000 > data/v2/r1/rec_v2_1e6.txt`; model of Table 5 at 2^20-1: `python3 code/sim/diag_model_v2.py --threads 12` | 14 min; 63 min; 1 s; 6 min |
| Table 7 | `bin/equal_keys data/v2/equal_keys.csv > data/v2/equal_keys_table.txt` | 4 s |
| Table 8, Remark 7, Section 10 | `code/sim/run_leafstat_heights.sh` | 6 min |
| Table 9 | `code/sim/run_timing.sh`, then `TAG=_run2 code/sim/run_timing.sh`; `python3 code/sim/timing_analyze.py > data/v2/timing_output.md` | 12 min per run |
| Section 7.1, Appendix G | `bin/checks_libs/depth data/checks_libs/depth_runs.csv > data/checks_libs/depth_summary.txt` and `bin/checks_libs/cmp_check_libstdcxx` (see "Third-party sources"); `python3 code/checks_libs/constants.py > data/checks_libs/constants_output.txt` | 76 s |
| Section 9.1 | `python3 code/verify/verify.py`; `python3 code/verify/check_mid.py`; `bin/kernel 4 12 9 data/kernel.csv > data/kernel_uniformity.txt`, then `python3 code/sim/kernel_analyze.py`; `bin/tree_enum 8 12 > data/tree_enum.csv`, then `python3 code/verify/tree_rec.py > data/tree_compare.txt` | 20 s |
| constants, Appendix F | `python3 code/verify/textbook_constant.py` (likewise `depth_limit_exponent.py`, `ideal_model_constants.py`, `appendix_a_check.py`); `bin/sedgewick_check 1000000` | 3 s |
| Section 10, tests | `bin/sort_patch_test check`; `bin/sort_patch_test_dbg check`; `bin/d1_equal_keys_check > data/v2/r1/d1_equal_keys_check.txt` | 7 s; 4 min; 4 s |
| derived numbers | `python3 code/sim/r1_analyze.py` (writes `data/v2/r1/r1_analysis.md`); `python3 code/sim/summary_counts.py > data/v2/summary_counts.txt` | 1 s |

The commands above write their outputs into `data/`; the stored outputs of `check_mid.py`, `kernel` and
`sort_patch_test` are in `data/v2/reruns/`.

## The patch

`patch/introsort-pivot.diff` is a `git diff` against GCC master 4f76e6b8a241. Only `__introsort_loop` changes, in
`libstdc++-v3/include/bits/stl_algo.h` (`std::sort`) and `bits/ranges_algo.h` (`std::ranges::sort`): after
partitioning, the pivot is swapped from `__first` to `__cut - 1` and excluded from both parts.
`__unguarded_partition_pivot`, which `std::nth_element` also uses, is unchanged, and no function is added.
On x86_64-pc-linux-gnu the full libstdc++ testsuite gives 20141 expected passes and no unexpected failure before
and after the patch; the tests of 25_algorithms under C++98, C++11, C++17 and C++20, in normal and debug mode,
give 6401 expected passes before and after (`data/libstdcxx_testsuite.txt`).

The programs that measure and test the patch (`code/sim/equal_keys.cpp`, `code/sim/timing.cpp`, `code/patch/`)
use `code/patch/sort_patch_copies.h`, which `code/fetch_third_party.sh` generates from GCC master 462db733c853
before and after this patch.

## Third-party sources

Not included. `code/fetch_third_party.sh` downloads them into `third_party/` at fixed revisions and checks each
against its SHA-256: `stl_algo.h` of seven GCC releases; `stl_algo.h`, `ranges_algo.h` and `stl_heap.h` of GCC
master 462db733c853; libc++ `sort.h` and `algorithm.cpp`; the MSVC STL `algorithm`; Rust's unstable sort and
pdqsort (read for Table 1); and GCC Bugzilla PR 57916 and 58437. From them it generates
`code/sim/realsort_copies.h`, `code/patch/sort_patch_copies.h` and `code/checks_libs/libcxx_introsort_copy.h`.

`code/checks_libs/depth.cpp` and `cmp_check.cpp` also include `gcc13_introsort_copy.h` and `msvc_sort_copy.h`,
hand-written standalone copies of `std::sort` of GCC 13.3 (`stl_algo.h` lines 85-103, 1792-1806, 1812-1830,
1836-1842, 1848, 1854-1865, 1871-1887, 1893-1900, 1905-1912, 1918-1935, 1942-1952) and of the MSVC STL
(`stl/inc/algorithm` lines 596, 8944-8965, 8968-8981, 8984-8998, 9001-9067, 9070-9076, 9079-9106, 9109-9114),
with two counters (largest depth reached, heapsort fallbacks) where the library tests its depth budget. They
are not distributed, so `build.sh` skips these two programs; their outputs are in `data/checks_libs/`.

## Use of AI tools

This work was done with help from AI assistants: Claude (Anthropic), both in chat and as Claude
Code, and Gemini (Google).

## How to cite

Efe Deniz Bağlar. *The pivot that stays behind: an average-case analysis of libstdc++'s std::sort.*
Version 1.0. Zenodo, 2026. https://doi.org/10.5281/zenodo.24848057

To cite all versions (this DOI always resolves to the latest one):
https://doi.org/10.5281/zenodo.24848056

```bibtex
@misc{baglar2026pivot,
  author    = {Ba{\u{g}}lar, Efe Deniz},
  title     = {The pivot that stays behind: an average-case analysis of libstdc++'s {std::sort}},
  year      = {2026},
  publisher = {Zenodo},
  version   = {1.0},
  doi       = {10.5281/zenodo.24848057},
  url       = {https://doi.org/10.5281/zenodo.24848057}
}
```

`CITATION.cff` has the same information.

## Licences

The paper, the data and the documents: CC BY 4.0. The code: MIT. The patch and `code/sim/equal_keys.cpp`:
GPL-3.0-or-later WITH GCC-exception-3.1, like the libstdc++ files they modify or copy. Details: `LICENSE.md`.
