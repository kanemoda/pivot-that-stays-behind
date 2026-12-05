# NUMBERS: every number of the paper and its source

One row per number of `paper/paper.tex` (statements, remarks, proofs, tables, captions, footnotes, percentages
and differences). Paths are relative to the repository root. `printed` is the number as written in
`paper/paper.tex`; `source value` is cut from the source file as written there, `{{x}}` marking the number x
inside a longer text when the bare number is ambiguous. A derived number gives a Python `formula` in
named source values (`F(a,b)` is a fraction, `log` the natural logarithm); `A--B` is a range and the
formula gives the pair; `V(S)` is a value with its standard error in units of the last digit.
`numbers/check_numbers.py` checks every row: the printed number occurs in `paper/paper.tex`, each source value
occurs in its file, and the value, or the formula, rounds half-up to the printed number.

Rows marked "as in the technical note" are the numbers of the statements, remarks and proofs taken from
`numbers/technical_note.tex`, where they are derived (constants, closed forms, model values, optimisation
results), plus every integer of at least 10 written as there. Row 74 cites `third_party/msvc/algorithm`,
which `code/fetch_third_party.sh` downloads. Not listed (they are not quantities): integers below 10
used as indices, exponents, coefficients or sizes inside formulas; plain powers 10^k and 2^k used as sizes
(n = 10^4, ..., 2^20 - 1, m = 10^3, ...); identifiers (dates and years, GCC releases and versions,
revision, PR and comment numbers, source line numbers, C++ and Java versions, the ORCID, the machine and
compiler names); section, theorem, table and equation numbers; the bibliography.

| # | printed | where | source file | source value | formula |
|---|---|---|---|---|---|
| 1 | `3.3691` | abstract, §1.1, §5.1, §7 (Cor. 3), Remark 7 context | numbers/technical_note.tex | `3.3691` |  |
| 2 | `\tfrac{30}{17}` | abstract, §1, §1.1, §3, §9.2, §11 | numbers/technical_note.tex | `\tfrac{30}{17}` |  |
| 3 | `\tfrac{12}{7}` | abstract, §1, §1.1, §3 | numbers/technical_note.tex | `\tfrac{12}{7}` |  |
| 4 | `16` | §1 (subarrays of at most 16 keys), Table 2, §5 (tau = 16), §10 (blocks of at most 16 keys) | numbers/technical_note.tex | `16` |  |
| 5 | `10^{13}` | §1, Remark 7 | numbers/technical_note.tex | `10^{13}` |  |
| 6 | `10^{20}` | §1, Remark 7 | numbers/technical_note.tex | `10^{20}` |  |
| 7 | `35/34` | §1, Remark 7, §9.2 | numbers/technical_note.tex | `35/34` |  |
| 8 | `42` | §1.1 and Theorem 3 (42/(K-2)) | numbers/technical_note.tex | `42` |  |
| 9 | `69` | §1.1 and Theorem 3 (69/sqrt K) | numbers/technical_note.tex | `69` |  |
| 10 | `\tfrac{8}{15}` | §1.1, §5.1 (pi) | numbers/technical_note.tex | `\tfrac{8}{15}` |  |
| 11 | `\tfrac{3}{15}` | §1.1, §5.1 (pi) | numbers/technical_note.tex | `\tfrac{3}{15}` |  |
| 12 | `\tfrac{4}{15}` | §1.1, §5.1 (pi) | numbers/technical_note.tex | `\tfrac{4}{15}` |  |
| 13 | `\tfrac{35974021}{21441420}` | §1.1, §8, App. F | numbers/technical_note.tex | `\tfrac{35974021}{21441420}` |  |
| 14 | `-0.68827` | §1.1, §8, App. F | numbers/technical_note.tex | `-0.68827` |  |
| 15 | `-0.2851` | §1.1, §8, §11 (model value) | numbers/technical_note.tex | `-0.2851` |  |
| 16 | `2.3353` | §1.1, §5.1, Cor. 3 | numbers/technical_note.tex | `2.3353` |  |
| 17 | `3.7917` | §1.1, Remark 7 (theta*) | numbers/technical_note.tex | `3.7917` |  |
| 18 | `2.26` | §2.2 and Table 2 (MSVC depth budget, about 2.26 log2 n) | numbers/technical_note.tex | `2.26` |  |
| 19 | `128` | Table 2 (libc++ ninther if m > 128) | numbers/technical_note.tex | `128` |  |
| 20 | `24` | Table 2 (libc++ cutoff m < 24) | numbers/technical_note.tex | `m<{{24}}` |  |
| 21 | `32` | Table 2 (MSVC cutoff m <= 32) | numbers/technical_note.tex | `m\le{{32}}` |  |
| 22 | `8.4` | §2.3 (Tourbin: fewer instruction reads, percent) | numbers/technical_note.tex | `8.4\%` |  |
| 23 | `1.18` | §3 (EW18: more than 1.18 n log n) | numbers/technical_note.tex | `1.18` |  |
| 24 | `1.223` | §3 | numbers/technical_note.tex | `1.223` |  |
| 25 | `1.188` | §3 | numbers/technical_note.tex | `1.188` |  |
| 26 | `3.192583` | §3, §7.1 | numbers/technical_note.tex | `3.192583` |  |
| 27 | `3.192570` | §3 footnote, §7 (printed by Devroye) | numbers/technical_note.tex | `3.192570` |  |
| 28 | `3.1925828` | §3 footnote, §7 | numbers/technical_note.tex | `3.1925828` |  |
| 29 | `2.885` | §7.1 (2/ln 2) | numbers/technical_note.tex | `2.885` |  |
| 30 | `5.810` | §7.1 (ideal ninther per factor 10) | numbers/technical_note.tex | `5.810` |  |
| 31 | `6.644` | §7.1 (depth limit per factor 10) | numbers/technical_note.tex | `6.644` |  |
| 32 | `0.485` | intuition of Prop. 3, proof of Prop. 3 | numbers/technical_note.tex | `0.485` |  |
| 33 | `\tfrac1{17}` | intuition of Thm 7, proof of Thm 7 (beta_F) | numbers/technical_note.tex | `\tfrac1{17}` |  |
| 34 | `\tfrac4{17}` | intuition of Thm 7, proof of Thm 7 (beta_E) | numbers/technical_note.tex | `\tfrac4{17}` |  |
| 35 | `400` | §9.1 (Stirling bounds for a < 400) | numbers/technical_note.tex | `$a<{{400}}$` |  |
| 36 | `600` | §9.1 (N <= 600) | numbers/technical_note.tex | `$N\le{{600}}$` |  |
| 37 | `0.28` | §9.2 (ratio formula) | numbers/technical_note.tex | `0.28` |  |
| 38 | `0.69` | §9.2 (ratio formula) | numbers/technical_note.tex | `0.69` |  |
| 39 | `0.24` | §9.2 (ratio formula) | numbers/technical_note.tex | `0.24` |  |
| 40 | `1.048` | §9.2 (value of the fraction at n = 10^6) | numbers/technical_note.tex | `which is ${{1.048}}$` |  |
| 41 | `1.029` | §9.2 (35/34) | numbers/technical_note.tex | `1.029` |  |
| 42 | `1.0562` | §9.2 (expansion and fraction at n = 10^4, 10^5, 10^6) | numbers/technical_note.tex | `1.0562` |  |
| 43 | `1.0509` | §9.2 (expansion and fraction at n = 10^4, 10^5, 10^6) | numbers/technical_note.tex | `1.0509` |  |
| 44 | `1.0473` | §9.2 (expansion and fraction at n = 10^4, 10^5, 10^6) | numbers/technical_note.tex | `1.0473` |  |
| 45 | `1.0579` | §9.2 (expansion and fraction at n = 10^4, 10^5, 10^6) | numbers/technical_note.tex | `1.0579` |  |
| 46 | `1.0520` | §9.2 (expansion and fraction at n = 10^4, 10^5, 10^6) | numbers/technical_note.tex | `1.0520` |  |
| 47 | `1.0481` | §9.2 (expansion and fraction at n = 10^4, 10^5, 10^6) | numbers/technical_note.tex | `1.0481` |  |
| 48 | `0.25` | §9.3 (predicted argmax for p = m/4); also Remark 7 (fit within 0.25) | numbers/technical_note.tex | `0.25` |  |
| 49 | `0.086` | §9.3 (predicted argmax for p = 0) | numbers/technical_note.tex | `0.086` |  |
| 50 | `-9.88` | §11, Remark 7 (fitted constant) | numbers/technical_note.tex | `-9.88` |  |
| 51 | `1.048` | §1 (measured ratio at n = 10^6, cmpstat_v2) | data/v2/cmpstat_v2.txt | `ratio {{1.04795}}` |  |
| 52 | `-0.2737` | §1.1, §11 (measured linear term at n = 10^4) | a: data/v2/cmpstat_v2.txt | a = `std::sort {{15.9798}}` | `a - F(30,17)*log(1e4)` |
| 53 | `-0.2737(18)` | §9.2 (measured linear term at n = 10^4, with se) | a: data/v2/cmpstat_v2.txt; sa: data/v2/cmpstat_v2.txt | a = `std::sort {{15.9798}}`; sa = `std::sort 15.9798 (se {{0.0018}})` | `(a - F(30,17)*log(1e4), sa)` |
| 54 | `-0.2722` | §1.1, §11 (measured linear term at n = 10^5) | a: data/v2/cmpstat_v2.txt | a = `std::sort {{20.0447}}` | `a - F(30,17)*log(1e5)` |
| 55 | `-0.2722(46)` | §9.2 (measured linear term at n = 10^5, with se) | a: data/v2/cmpstat_v2.txt; sa: data/v2/cmpstat_v2.txt | a = `std::sort {{20.0447}}`; sa = `std::sort 20.0447 (se {{0.0046}})` | `(a - F(30,17)*log(1e5), sa)` |
| 56 | `15.9798(18)` | Table 4, std::sort measured, n = 10^4 | data/v2/cmpstat_v2.txt | `std::sort {{15.9798 (se 0.0018)}}` |  |
| 57 | `15.1014(17)` | Table 4, variant measured, n = 10^4 | data/v2/cmpstat_v2.txt | `variant {{15.1014 (se 0.0017)}}` |  |
| 58 | `40{,}000` | Table 4 caption (inputs), n = 10^4 | data/v2/cmpstat_v2.txt | `runs={{40000}}` |  |
| 59 | `20.0447(46)` | Table 4, std::sort measured, n = 10^5 | data/v2/cmpstat_v2.txt | `std::sort {{20.0447 (se 0.0046)}}` |  |
| 60 | `19.0530(44)` | Table 4, variant measured, n = 10^5 | data/v2/cmpstat_v2.txt | `variant {{19.0530 (se 0.0044)}}` |  |
| 61 | `6{,}000` | Table 4 caption (inputs), n = 10^5 | data/v2/cmpstat_v2.txt | `runs={{6000}}` |  |
| 62 | `1.0582(1)` | Table 4 and §9.2, measured ratio, n = 10^4 | r: data/v2/logs/cmpstat_v2.err; sr: data/v2/logs/cmpstat_v2.err | r = `n=10000 ratio {{1.058167}}`; sr = `se_ratio {{0.000104}}` | `(r, sr)` |
| 63 | `1.0521(2)` | Table 4 and §9.2, measured ratio, n = 10^5 | r: data/v2/logs/cmpstat_v2.err; sr: data/v2/logs/cmpstat_v2.err | r = `n=100000 ratio {{1.052054}}`; sr = `se_ratio {{0.000210}}` | `(r, sr)` |
| 64 | `15.9691` | Table 4, std::sort model (rec.cpp), n = 10^4 | numbers/technical_note.tex | `15.9691` |  |
| 65 | `20.0319` | Table 4, std::sort model (rec.cpp), n = 10^5 | numbers/technical_note.tex | `20.0319` |  |
| 66 | `24.0952` | Table 4, std::sort model (rec.cpp), n = 10^6 | numbers/technical_note.tex | `24.0952` |  |
| 67 | `15.1023` | Table 4, variant recurrence (rec.cpp), n = 10^4 | numbers/technical_note.tex | `15.1023` |  |
| 68 | `19.0484` | Table 4, variant recurrence (rec.cpp), n = 10^5 | numbers/technical_note.tex | `19.0484` |  |
| 69 | `22.9955` | Table 4, variant recurrence (rec.cpp), n = 10^6 | numbers/technical_note.tex | `22.9955` |  |
| 70 | `1.0574` | Table 4, ratio model, n = 10^4 | numbers/technical_note.tex | `1.0574` |  |
| 71 | `1.0516` | Table 4, ratio model, n = 10^5 | numbers/technical_note.tex | `1.0516` |  |
| 72 | `1.0478` | Table 4, ratio model, n = 10^6 | numbers/technical_note.tex | `1.0478` |  |
| 73 | `0.01` | §9.2 (model low by about 0.01 n; at n = 10^4) | a: data/v2/cmpstat_v2.txt; b: numbers/technical_note.tex | a = `std::sort {{15.9798}}`; b = `15.9691` | `a - b` |
| 74 | `1.5` | §2.2 footnote (MSVC code comment) | third_party/msvc/algorithm | `allow {{1.5}} log2(N) divisions` |  |
| 75 | `37` | §2.2 footnote (MSVC levels at n = 100000) | data/checks_libs/constants_output.txt | `levels allowed = {{37}}` |  |
| 76 | `45` | §2.2 footnote (MSVC levels at n = 1000000) | data/checks_libs/constants_output.txt | `levels allowed = {{45}}` |  |
| 77 | `53` | §2.2 footnote (MSVC levels at n = 10000000) | data/checks_libs/constants_output.txt | `levels allowed = {{53}}` |  |
| 78 | `2--3` | §2.3 (Tourbin: speed-up 2-3 percent) | a: data/checks_libs/pr57916_quotes.txt; b: data/checks_libs/pr57916_quotes.txt | a = `{{2%}} to %3`; b = `2% to {{%3}}` | `(a, b)` |
| 79 | `9.48` | §2.3 (Tourbin, seconds before) | data/checks_libs/pr57916_quotes.txt | `9.48` |  |
| 80 | `9.29` | §2.3 (Tourbin, seconds after) | data/checks_libs/pr57916_quotes.txt | `9.29` |  |
| 81 | `64\cdot2^{20}` | §2.3 (Tourbin: number of ints) | a: data/checks_libs/pr57916_quotes.txt | a = `({{64}} << 20)` | `a*2**20` |
| 82 | `20` | Table 3 caption (random inputs) | data/realsort_1e6.txt | `random inputs={{20}}` |  |
| 83 | `38` | Table 3, 4.5.0 descending: depth of the subarray handed to heapsort = limit L | data/realsort_1e6.txt | `limit={{38}} random` |  |
| 84 | `17.20` | Table 3, 4.4.7, ascending, comparisons per key | data/realsort_1e6.txt | `real gcc 4.4.7         {{17.20}}         17196619       15.0      0/1` |  |
| 85 | `15` | Table 3, 4.4.7, ascending, largest depth at which a step ran | data/realsort_1e6.txt | `real gcc 4.4.7         17.20         17196619       {{15.0}}      0/1` |  |
| 86 | `17.20` | Table 3, 4.4.7, descending, comparisons per key | data/realsort_1e6.txt | `real gcc 4.4.7         {{17.20}}         17196621       15.0      0/1` |  |
| 87 | `15` | Table 3, 4.4.7, descending, largest depth at which a step ran | data/realsort_1e6.txt | `real gcc 4.4.7         17.20         17196621       {{15.0}}      0/1` |  |
| 88 | `18.21` | Table 3, 4.5.0, ascending, comparisons per key | data/realsort_1e6.txt | `real gcc 4.5.0         {{18.21}}         18208680       16.0      0/1` |  |
| 89 | `16` | Table 3, 4.5.0, ascending, largest depth at which a step ran | data/realsort_1e6.txt | `real gcc 4.5.0         18.21         18208680       {{16.0}}      0/1` |  |
| 90 | `58.41` | Table 3, 4.5.0, descending, comparisons per key | data/realsort_1e6.txt | `real gcc 4.5.0         {{58.41}}         58410500       37.0      1/1` |  |
| 91 | `37` | Table 3, 4.5.0, descending, largest depth at which a step ran | data/realsort_1e6.txt | `real gcc 4.5.0         58.41         58410500       {{37.0}}      1/1` |  |
| 92 | `18.17` | Table 3, 4.8.2, ascending, comparisons per key | data/realsort_1e6.txt | `real gcc 4.8.2         {{18.17}}         18170260       16.0      0/1` |  |
| 93 | `16` | Table 3, 4.8.2, ascending, largest depth at which a step ran | data/realsort_1e6.txt | `real gcc 4.8.2         18.17         18170260       {{16.0}}      0/1` |  |
| 94 | `18.13` | Table 3, 4.8.2, descending, comparisons per key | data/realsort_1e6.txt | `real gcc 4.8.2         {{18.13}}         18131082       15.0      0/1` |  |
| 95 | `15` | Table 3, 4.8.2, descending, largest depth at which a step ran | data/realsort_1e6.txt | `real gcc 4.8.2         18.13         18131082       {{15.0}}      0/1` |  |
| 96 | `25.60` | Table 3, 4.8.3, ascending, comparisons per key | data/realsort_1e6.txt | `real gcc 4.8.3         {{25.60}}         25604781       30.0      0/1` |  |
| 97 | `30` | Table 3, 4.8.3, ascending, largest depth at which a step ran | data/realsort_1e6.txt | `real gcc 4.8.3         25.60         25604781       {{30.0}}      0/1` |  |
| 98 | `18.13` | Table 3, 4.8.3, descending, comparisons per key | data/realsort_1e6.txt | `real gcc 4.8.3         {{18.13}}         18131082       15.0      0/1` |  |
| 99 | `15` | Table 3, 4.8.3, descending, largest depth at which a step ran | data/realsort_1e6.txt | `real gcc 4.8.3         18.13         18131082       {{15.0}}      0/1` |  |
| 100 | `18.17` | §2.3 text (4.8.2 ascending) | data/realsort_1e6.txt | `real gcc 4.8.2         {{18.17}}         18170260       16.0      0/1` |  |
| 101 | `25.60` | §2.3 text (4.8.3 ascending) | data/realsort_1e6.txt | `real gcc 4.8.3         {{25.60}}         25604781       30.0      0/1` |  |
| 102 | `16` | §2.3 text (depth 4.8.2 ascending) | data/realsort_1e6.txt | `real gcc 4.8.2         18.17         18170260       {{16.0}}      0/1` |  |
| 103 | `30` | §2.3 text (depth 4.8.3 ascending) | data/realsort_1e6.txt | `real gcc 4.8.3         25.60         25604781       {{30.0}}      0/1` |  |
| 104 | `58.41` | §2.3 text (4.5.0/4.8.1 descending) | data/realsort_1e6.txt | `real gcc 4.5.0         {{58.41}}         58410500       37.0      1/1` |  |
| 105 | `17.46(9)` | Remark 6 and Table 6 (m P(p'=floor(s/2)) at p = M, m = 1000, with se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `500   0.00415        3.954       12.838       {{17.463}}        6.356       13.877       0.0790          0   0.9681`; sa = `m*P(p'=M_s) {{0.0926}}` | `(a, sa)` |
| 106 | `36.6(5)` | Remark 6 and Table 6 (m P(p'=floor(s/2)) at p = M, m = 4000, with se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `2000   0.00098        4.187       12.987       {{36.627}}        6.959       19.160       0.0815          0   0.9920`; sa = `m*P(p'=M_s) {{0.4919}}` | `(a, sa)` |
| 107 | `69.0(23)` | Remark 6 and Table 6 (m P(p'=floor(s/2)) at p = M, m = 16000, with se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `8000   0.00026        4.720       13.280       {{69.040}}        7.638       29.760       0.0840          0   0.9979`; sa = `m*P(p'=M_s) {{2.3451}}` | `(a, sa)` |
| 108 | `2.97(2)` | Remark 6 (ratio to (m^(1/3) - sqrt 17), m = 1000, with se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `500   0.00415        3.954       12.838       {{17.463}}        6.356       13.877       0.0790          0   0.9681`; sa = `m*P(p'=M_s) {{0.0926}}` | `(a/(1000**(1/3) - sqrt(17)), sa/(1000**(1/3) - sqrt(17)))` |
| 109 | `3.12(4)` | Remark 6 (ratio to (m^(1/3) - sqrt 17), m = 4000, with se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `2000   0.00098        4.187       12.987       {{36.627}}        6.959       19.160       0.0815          0   0.9920`; sa = `m*P(p'=M_s) {{0.4919}}` | `(a/(4000**(1/3) - sqrt(17)), sa/(4000**(1/3) - sqrt(17)))` |
| 110 | `3.28(11)` | Remark 6 (ratio to (m^(1/3) - sqrt 17), m = 16000, with se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `8000   0.00026        4.720       13.280       {{69.040}}        7.638       29.760       0.0840          0   0.9979`; sa = `m*P(p'=M_s) {{2.3451}}` | `(a/(16000**(1/3) - sqrt(17)), sa/(16000**(1/3) - sqrt(17)))` |
| 111 | `17` | Remark 6, Table 6 caption (K = 17) | data/v2/hazard_v2_m1000.txt | `K={{17}}` |  |
| 112 | `2.01(3)` | Table 6, p = 0, P1, m = 1000 (value, se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `0   0.49992        {{2.009}}        6.098        0.921        2.146        4.183       0.0780          0   0.4997`; sa = `m*P(p'<=1) {{0.0317}}` | `(a, sa)` |
| 113 | `2.0(1)` | Table 6, p = 0, P1, m = 4000 (value, se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `0   0.50065        {{2.047}}        6.020        1.133        2.091        6.140       0.0813          0   0.4993`; sa = `m*P(p'<=1) {{0.1168}}` | `(a, sa)` |
| 114 | `2.2(4)` | Table 6, p = 0, P1, m = 16000 (value, se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `0   0.50064        {{2.160}}        6.160        1.600        2.225        9.680       0.0838          0   0.4994`; sa = `m*P(p'<=1) {{0.4157}}` | `(a, sa)` |
| 115 | `0.92(2)` | Table 6, p = 0, Pmid, m = 1000 (value, se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `0   0.49992        2.009        6.098        {{0.921}}        2.146        4.183       0.0780          0   0.4997`; sa = `m*P(p'=M_s) {{0.0214}}` | `(a, sa)` |
| 116 | `1.13(9)` | Table 6, p = 0, Pmid, m = 4000 (value, se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `0   0.50065        2.047        6.020        {{1.133}}        2.091        6.140       0.0813          0   0.4993`; sa = `m*P(p'=M_s) {{0.0869}}` | `(a, sa)` |
| 117 | `1.6(4)` | Table 6, p = 0, Pmid, m = 16000 (value, se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `0   0.50064        2.160        6.160        {{1.600}}        2.225        9.680       0.0838          0   0.4994`; sa = `m*P(p'=M_s) {{0.3578}}` | `(a, sa)` |
| 118 | `2.15(2)` | Table 6, p = 0, hazard, m = 1000 (value, se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `0   0.49992        2.009        6.098        0.921        {{2.146}}        4.183       0.0780          0   0.4997`; sa = `m*hazard {{0.0224}}` | `(a, sa)` |
| 119 | `2.09(8)` | Table 6, p = 0, hazard, m = 4000 (value, se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `0   0.50065        2.047        6.020        1.133        {{2.091}}        6.140       0.0813          0   0.4993`; sa = `m*hazard {{0.0827}}` | `(a, sa)` |
| 120 | `2.2(3)` | Table 6, p = 0, hazard, m = 16000 (value, se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `0   0.50064        2.160        6.160        1.600        {{2.225}}        9.680       0.0838          0   0.4994`; sa = `m*hazard {{0.3130}}` | `(a, sa)` |
| 121 | `4.18(5)` | Table 6, p = 0, maxpmf, m = 1000 (value, se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `0   0.49992        2.009        6.098        0.921        2.146        {{4.183}}       0.0780          0   0.4997`; sa = `m*maxpmf {{0.0456}}` | `(a, sa)` |
| 122 | `6.1(2)` | Table 6, p = 0, maxpmf, m = 4000 (value, se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `0   0.50065        2.047        6.020        1.133        2.091        {{6.140}}       0.0813          0   0.4993`; sa = `m*maxpmf {{0.2022}}` | `(a, sa)` |
| 123 | `9.7(9)` | Table 6, p = 0, maxpmf, m = 16000 (value, se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `0   0.50064        2.160        6.160        1.600        2.225        {{9.680}}       0.0838          0   0.4994`; sa = `m*maxpmf {{0.8797}}` | `(a, sa)` |
| 124 | `3.03(4)` | Table 6, p = m/4, P1, m = 1000 (value, se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `250   0.00003        {{3.028}}        9.046        3.225        3.051        8.620       0.2390          0   0.9993`; sa = `m*P(p'<=1) {{0.0389}}` | `(a, sa)` |
| 125 | `3.0(1)` | Table 6, p = m/4, P1, m = 4000 (value, se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `1000   0.00001        {{3.007}}        8.560        3.240        2.967       12.620       0.2405          0   1.0000`; sa = `m*P(p'<=1) {{0.1415}}` | `(a, sa)` |
| 126 | `3.1(5)` | Table 6, p = m/4, P1, m = 16000 (value, se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `4000   0.00000        {{3.120}}        9.040        2.240        2.957       18.640       0.2474          0   1.0000`; sa = `m*P(p'<=1) {{0.4996}}` | `(a, sa)` |
| 127 | `3.23(4)` | Table 6, p = m/4, Pmid, m = 1000 (value, se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `250   0.00003        3.028        9.046        {{3.225}}        3.051        8.620       0.2390          0   0.9993`; sa = `m*P(p'=M_s) {{0.0401}}` | `(a, sa)` |
| 128 | `3.2(1)` | Table 6, p = m/4, Pmid, m = 4000 (value, se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `1000   0.00001        3.007        8.560        {{3.240}}        2.967       12.620       0.2405          0   1.0000`; sa = `m*P(p'=M_s) {{0.1469}}` | `(a, sa)` |
| 129 | `2.2(4)` | Table 6, p = m/4, Pmid, m = 16000 (value, se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `4000   0.00000        3.120        9.040        {{2.240}}        2.957       18.640       0.2474          0   1.0000`; sa = `m*P(p'=M_s) {{0.4233}}` | `(a, sa)` |
| 130 | `3.05(3)` | Table 6, p = m/4, hazard, m = 1000 (value, se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `250   0.00003        3.028        9.046        3.225        {{3.051}}        8.620       0.2390          0   0.9993`; sa = `m*hazard {{0.0275}}` | `(a, sa)` |
| 131 | `3.0(1)` | Table 6, p = m/4, hazard, m = 4000 (value, se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `1000   0.00001        3.007        8.560        3.240        {{2.967}}       12.620       0.2405          0   1.0000`; sa = `m*hazard {{0.0994}}` | `(a, sa)` |
| 132 | `3.0(3)` | Table 6, p = m/4, hazard, m = 16000 (value, se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `4000   0.00000        3.120        9.040        2.240        {{2.957}}       18.640       0.2474          0   1.0000`; sa = `m*hazard {{0.3439}}` | `(a, sa)` |
| 133 | `8.62(7)` | Table 6, p = m/4, maxpmf, m = 1000 (value, se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `250   0.00003        3.028        9.046        3.225        3.051        {{8.620}}       0.2390          0   0.9993`; sa = `m*maxpmf {{0.0654}}` | `(a, sa)` |
| 134 | `12.6(3)` | Table 6, p = m/4, maxpmf, m = 4000 (value, se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `1000   0.00001        3.007        8.560        3.240        2.967       {{12.620}}       0.2405          0   1.0000`; sa = `m*maxpmf {{0.2896}}` | `(a, sa)` |
| 135 | `18.6(12)` | Table 6, p = m/4, maxpmf, m = 16000 (value, se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `4000   0.00000        3.120        9.040        2.240        2.957       {{18.640}}       0.2474          0   1.0000`; sa = `m*maxpmf {{1.2204}}` | `(a, sa)` |
| 136 | `3.95(4)` | Table 6, p = M, P1, m = 1000 (value, se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `500   0.00415        {{3.954}}       12.838       17.463        6.356       13.877       0.0790          0   0.9681`; sa = `m*P(p'<=1) {{0.0444}}` | `(a, sa)` |
| 137 | `4.2(2)` | Table 6, p = M, P1, m = 4000 (value, se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `2000   0.00098        {{4.187}}       12.987       36.627        6.959       19.160       0.0815          0   0.9920`; sa = `m*P(p'<=1) {{0.1670}}` | `(a, sa)` |
| 138 | `4.7(6)` | Table 6, p = M, P1, m = 16000 (value, se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `8000   0.00026        {{4.720}}       13.280       69.040        7.638       29.760       0.0840          0   0.9979`; sa = `m*P(p'<=1) {{0.6144}}` | `(a, sa)` |
| 139 | `17.46(9)` | Table 6, p = M, Pmid, m = 1000 (value, se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `500   0.00415        3.954       12.838       {{17.463}}        6.356       13.877       0.0790          0   0.9681`; sa = `m*P(p'=M_s) {{0.0926}}` | `(a, sa)` |
| 140 | `36.6(5)` | Table 6, p = M, Pmid, m = 4000 (value, se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `2000   0.00098        4.187       12.987       {{36.627}}        6.959       19.160       0.0815          0   0.9920`; sa = `m*P(p'=M_s) {{0.4919}}` | `(a, sa)` |
| 141 | `69.0(23)` | Table 6, p = M, Pmid, m = 16000 (value, se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `8000   0.00026        4.720       13.280       {{69.040}}        7.638       29.760       0.0840          0   0.9979`; sa = `m*P(p'=M_s) {{2.3451}}` | `(a, sa)` |
| 142 | `6.36(3)` | Table 6, p = M, hazard, m = 1000 (value, se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `500   0.00415        3.954       12.838       17.463        {{6.356}}       13.877       0.0790          0   0.9681`; sa = `m*hazard {{0.0326}}` | `(a, sa)` |
| 143 | `7.0(1)` | Table 6, p = M, hazard, m = 4000 (value, se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `2000   0.00098        4.187       12.987       36.627        {{6.959}}       19.160       0.0815          0   0.9920`; sa = `m*hazard {{0.1237}}` | `(a, sa)` |
| 144 | `7.6(5)` | Table 6, p = M, hazard, m = 16000 (value, se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `8000   0.00026        4.720       13.280       69.040        {{7.638}}       29.760       0.0840          0   0.9979`; sa = `m*hazard {{0.4571}}` | `(a, sa)` |
| 145 | `13.88(8)` | Table 6, p = M, maxpmf, m = 1000 (value, se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `500   0.00415        3.954       12.838       17.463        6.356       {{13.877}}       0.0790          0   0.9681`; sa = `m*maxpmf {{0.0827}}` | `(a, sa)` |
| 146 | `19.2(4)` | Table 6, p = M, maxpmf, m = 4000 (value, se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `2000   0.00098        4.187       12.987       36.627        6.959       {{19.160}}       0.0815          0   0.9920`; sa = `m*maxpmf {{0.3565}}` | `(a, sa)` |
| 147 | `29.8(15)` | Table 6, p = M, maxpmf, m = 16000 (value, se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `8000   0.00026        4.720       13.280       69.040        7.638       {{29.760}}       0.0840          0   0.9979`; sa = `m*maxpmf {{1.5415}}` | `(a, sa)` |
| 148 | `9.40(7)` | Table 6, p = 3m/4, P1, m = 1000 (value, se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `750   0.00000        {{9.403}}       31.176        2.938       10.098       11.133       0.0140          0   0.9993`; sa = `m*P(p'<=1) {{0.0682}}` | `(a, sa)` |
| 149 | `8.9(2)` | Table 6, p = 3m/4, P1, m = 4000 (value, se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `3000   0.00000        {{8.880}}       27.560        3.053        9.274       15.547       0.0168          0   1.0000`; sa = `m*P(p'<=1) {{0.2430}}` | `(a, sa)` |
| 150 | `9.3(9)` | Table 6, p = 3m/4, P1, m = 16000 (value, se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `12000   0.00000        {{9.280}}       27.920        2.560        9.102       24.160       0.0168          0   1.0000`; sa = `m*P(p'<=1) {{0.8614}}` | `(a, sa)` |
| 151 | `2.94(4)` | Table 6, p = 3m/4, Pmid, m = 1000 (value, se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `750   0.00000        9.403       31.176        {{2.938}}       10.098       11.133       0.0140          0   0.9993`; sa = `m*P(p'=M_s) {{0.0383}}` | `(a, sa)` |
| 152 | `3.1(1)` | Table 6, p = 3m/4, Pmid, m = 4000 (value, se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `3000   0.00000        8.880       27.560        {{3.053}}        9.274       15.547       0.0168          0   1.0000`; sa = `m*P(p'=M_s) {{0.1426}}` | `(a, sa)` |
| 153 | `2.6(5)` | Table 6, p = 3m/4, Pmid, m = 16000 (value, se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `12000   0.00000        9.280       27.920        {{2.560}}        9.102       24.160       0.0168          0   1.0000`; sa = `m*P(p'=M_s) {{0.4525}}` | `(a, sa)` |
| 154 | `10.10(5)` | Table 6, p = 3m/4, hazard, m = 1000 (value, se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `750   0.00000        9.403       31.176        2.938       {{10.098}}       11.133       0.0140          0   0.9993`; sa = `m*hazard {{0.0481}}` | `(a, sa)` |
| 155 | `9.3(2)` | Table 6, p = 3m/4, hazard, m = 4000 (value, se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `3000   0.00000        8.880       27.560        3.053        {{9.274}}       15.547       0.0168          0   1.0000`; sa = `m*hazard {{0.1722}}` | `(a, sa)` |
| 156 | `9.1(6)` | Table 6, p = 3m/4, hazard, m = 16000 (value, se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `12000   0.00000        9.280       27.920        2.560        {{9.102}}       24.160       0.0168          0   1.0000`; sa = `m*hazard {{0.5856}}` | `(a, sa)` |
| 157 | `11.13(7)` | Table 6, p = 3m/4, maxpmf, m = 1000 (value, se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `750   0.00000        9.403       31.176        2.938       10.098       {{11.133}}       0.0140          0   0.9993`; sa = `m*maxpmf {{0.0742}}` | `(a, sa)` |
| 158 | `15.5(3)` | Table 6, p = 3m/4, maxpmf, m = 4000 (value, se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `3000   0.00000        8.880       27.560        3.053        9.274       {{15.547}}       0.0168          0   1.0000`; sa = `m*maxpmf {{0.3213}}` | `(a, sa)` |
| 159 | `24.2(14)` | Table 6, p = 3m/4, maxpmf, m = 16000 (value, se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `12000   0.00000        9.280       27.920        2.560        9.102       {{24.160}}       0.0168          0   1.0000`; sa = `m*maxpmf {{1.3892}}` | `(a, sa)` |
| 160 | `9.05(7)` | Table 6, p = m-2floor(sqrt m), P1, m = 1000 (value, se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `938   0.00000        {{9.047}}       11.933        1.244        6.143        5.687       0.0000          0   0.9993`; sa = `m*P(p'<=1) {{0.0670}}` | `(a, sa)` |
| 161 | `9.7(3)` | Table 6, p = m-2floor(sqrt m), P1, m = 4000 (value, se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `3874   0.00000        {{9.687}}       12.227        0.853        6.395        6.227       0.0000          0   1.0000`; sa = `m*P(p'<=1) {{0.2538}}` | `(a, sa)` |
| 162 | `9.8(9)` | Table 6, p = m-2floor(sqrt m), P1, m = 16000 (value, se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `15748   0.00000        {{9.760}}       11.680        0.320        6.372        6.160       0.0000          0   1.0000`; sa = `m*P(p'<=1) {{0.8834}}` | `(a, sa)` |
| 163 | `1.24(2)` | Table 6, p = m-2floor(sqrt m), Pmid, m = 1000 (value, se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `938   0.00000        9.047       11.933        {{1.244}}        6.143        5.687       0.0000          0   0.9993`; sa = `m*P(p'=M_s) {{0.0249}}` | `(a, sa)` |
| 164 | `0.85(8)` | Table 6, p = m-2floor(sqrt m), Pmid, m = 4000 (value, se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `3874   0.00000        9.687       12.227        {{0.853}}        6.395        6.227       0.0000          0   1.0000`; sa = `m*P(p'=M_s) {{0.0754}}` | `(a, sa)` |
| 165 | `0.3(2)` | Table 6, p = m-2floor(sqrt m), Pmid, m = 16000 (value, se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `15748   0.00000        9.760       11.680        {{0.320}}        6.372        6.160       0.0000          0   1.0000`; sa = `m*P(p'=M_s) {{0.1600}}` | `(a, sa)` |
| 166 | `6.14(4)` | Table 6, p = m-2floor(sqrt m), hazard, m = 1000 (value, se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `938   0.00000        9.047       11.933        1.244        {{6.143}}        5.687       0.0000          0   0.9993`; sa = `m*hazard {{0.0434}}` | `(a, sa)` |
| 167 | `6.4(2)` | Table 6, p = m-2floor(sqrt m), hazard, m = 4000 (value, se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `3874   0.00000        9.687       12.227        0.853        {{6.395}}        6.227       0.0000          0   1.0000`; sa = `m*hazard {{0.1633}}` | `(a, sa)` |
| 168 | `6.4(6)` | Table 6, p = m-2floor(sqrt m), hazard, m = 16000 (value, se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `15748   0.00000        9.760       11.680        0.320        {{6.372}}        6.160       0.0000          0   1.0000`; sa = `m*hazard {{0.5711}}` | `(a, sa)` |
| 169 | `5.69(5)` | Table 6, p = m-2floor(sqrt m), maxpmf, m = 1000 (value, se) | a: data/v2/hazard_v2_m1000.txt; sa: data/v2/logs/hazard_v2_m1000.err | a = `938   0.00000        9.047       11.933        1.244        6.143        {{5.687}}       0.0000          0   0.9993`; sa = `m*maxpmf {{0.0532}}` | `(a, sa)` |
| 170 | `6.2(2)` | Table 6, p = m-2floor(sqrt m), maxpmf, m = 4000 (value, se) | a: data/v2/hazard_v2_m4000.txt; sa: data/v2/logs/hazard_v2_m4000.err | a = `3874   0.00000        9.687       12.227        0.853        6.395        {{6.227}}       0.0000          0   1.0000`; sa = `m*maxpmf {{0.2036}}` | `(a, sa)` |
| 171 | `6.2(7)` | Table 6, p = m-2floor(sqrt m), maxpmf, m = 16000 (value, se) | a: data/v2/hazard_v2_m16000.txt; sa: data/v2/logs/hazard_v2_m16000.err | a = `15748   0.00000        9.760       11.680        0.320        6.372        {{6.160}}       0.0000          0   1.0000`; sa = `m*maxpmf {{0.7019}}` | `(a, sa)` |
| 172 | `2\cdot10^6` | Table 6 caption (inputs, m = 1000) | data/v2/hazard_v2_m1000.txt | `samples={{2000000}}` |  |
| 173 | `6\cdot10^5` | Table 6 caption (inputs, m = 4000) | data/v2/hazard_v2_m4000.txt | `samples={{600000}}` |  |
| 174 | `2\cdot10^5` | Table 6 caption (inputs, m = 16000) | data/v2/hazard_v2_m16000.txt | `samples={{200000}}` |  |
| 175 | `10^3` | Table 6 caption (m) | data/v2/hazard_v2_m1000.txt | `m={{1000}} samples` |  |
| 176 | `4\cdot10^3` | Table 6 caption (m) | data/v2/hazard_v2_m4000.txt | `m={{4000}} samples` |  |
| 177 | `1.6\cdot10^4` | Table 6 caption (m) | data/v2/hazard_v2_m16000.txt | `m={{16000}} samples` |  |
| 178 | `938` | Table 6 caption (p = m - 2 floor(sqrt m) at m = 1000) | data/v2/hazard_v2_m1000.txt | `{{938}}   0.00000        9.047       11.933        1.244        6.143        5.687       0.0000          0   0.9993` |  |
| 179 | `3874` | Table 6 caption (p = m - 2 floor(sqrt m) at m = 4000) | data/v2/hazard_v2_m4000.txt | `{{3874}}   0.00000        9.687       12.227        0.853        6.395        6.227       0.0000          0   1.0000` |  |
| 180 | `15748` | Table 6 caption (p = m - 2 floor(sqrt m) at m = 16000) | data/v2/hazard_v2_m16000.txt | `{{15748}}   0.00000        9.760       11.680        0.320        6.372        6.160       0.0000          0   1.0000` |  |
| 181 | `12{,}000` | §9.3 (tests of Lemma 5 per row) | a: code/sim/hazard_v2.cpp; b: code/sim/hazard_v2.cpp | a = `it<{{4000}}`; b = `Ys[{{3}}]` | `a*b` |
| 182 | `10` | §9.3 (largest hazard times m, about 10) | data/v2/hazard_v2_m1000.txt | `750   0.00000        9.403       31.176        2.938       {{10.098}}       11.133       0.0140          0   0.9993` |  |
| 183 | `0.239` | §9.3 (argmax y/m, p = m/4, smallest, m = 1000) | data/v2/hazard_v2_m1000.txt | `250   0.00003        3.028        9.046        3.225        3.051        8.620       {{0.2390}}          0   0.9993` |  |
| 184 | `0.247` | §9.3 (argmax y/m, p = m/4, largest, m = 16000) | data/v2/hazard_v2_m16000.txt | `4000   0.00000        3.120        9.040        2.240        2.957       18.640       {{0.2474}}          0   1.0000` |  |
| 185 | `0.078` | §9.3 (argmax y/m, p = 0, smallest, m = 1000) | data/v2/hazard_v2_m1000.txt | `0   0.49992        2.009        6.098        0.921        2.146        4.183       {{0.0780}}          0   0.4997` |  |
| 186 | `0.084` | §9.3 (argmax y/m, p = 0, largest, m = 16000) | data/v2/hazard_v2_m16000.txt | `0   0.50064        2.160        6.160        1.600        2.225        9.680       {{0.0838}}          0   0.4994` |  |
| 187 | `1{,}548{,}384` | Table 5, n = 10000, real, inputs run | data/v2/depth_results_v2.csv | `10000,26,real,{{1548384}},160` |  |
| 188 | `160` | Table 5, n = 10000, real, inputs reaching the limit | data/v2/depth_results_v2.csv | `10000,26,real,1548384,{{160}}` |  |
| 189 | `15{,}483{,}840` | Table 5, n = 10000, model1, inputs run | data/v2/depth_results_v2.csv | `10000,26,model1,{{15483840}},1459` |  |
| 190 | `1459` | Table 5, n = 10000, model1, inputs reaching the limit | data/v2/depth_results_v2.csv | `10000,26,model1,15483840,{{1459}}` |  |
| 191 | `48{,}960` | Table 5, n = 1000000, real, inputs run | data/v2/replication/depth_results_v2.csv | `1000000,38,real,{{48960}},402` |  |
| 192 | `402` | Table 5, n = 1000000, real, inputs reaching the limit | data/v2/replication/depth_results_v2.csv | `1000000,38,real,48960,{{402}}` |  |
| 193 | `489{,}600` | Table 5, n = 1000000, model1, inputs run | data/v2/replication/depth_results_v2.csv | `1000000,38,model1,{{489600}},4264` |  |
| 194 | `4264` | Table 5, n = 1000000, model1, inputs reaching the limit | data/v2/replication/depth_results_v2.csv | `1000000,38,model1,489600,{{4264}}` |  |
| 195 | `41{,}580` | Table 5, n = 1048575, real, inputs run | data/v2/replication/depth_results_v2.csv | `1048575,38,real,{{41580}},418` |  |
| 196 | `418` | Table 5, n = 1048575, real, inputs reaching the limit | data/v2/replication/depth_results_v2.csv | `1048575,38,real,41580,{{418}}` |  |
| 197 | `1{,}663{,}200` | Table 5, n = 1048575, model1, inputs run | data/v2/diag/depth_results_v2.csv | `1048575,38,model1,{{1663200}},17060` |  |
| 198 | `17{,}060` | Table 5, n = 1048575, model1, inputs reaching the limit | data/v2/diag/depth_results_v2.csv | `1048575,38,model1,1663200,{{17060}}` |  |
| 199 | `79` | §9.3 (textbook model at 10^6, inputs reaching the limit) | data/v2/depth_results_v2.csv | `model0,146880,{{79}}` |  |
| 200 | `146{,}880` | §9.3 (textbook model at 10^6, inputs run) | data/v2/depth_results_v2.csv | `model0,{{146880}},79` |  |
| 201 | `20.11` | §7.1 table, libc++ int, mean depth at n = 100000 | data/checks_libs/depth_summary.txt | `mean= {{20.11}} min` |  |
| 202 | `25.99` | §7.1 table, libc++ int, mean depth at n = 1000000 | data/checks_libs/depth_summary.txt | `mean= {{25.99}} min` |  |
| 203 | `31.80` | §7.1 table, libc++ int, mean depth at n = 10000000 | data/checks_libs/depth_summary.txt | `mean= {{31.80}} min` |  |
| 204 | `5.88` | §7.1 table, libc++ int, increment 10^5 to 10^6 | a: data/checks_libs/depth_summary.txt; b: data/checks_libs/depth_summary.txt | a = `mean= {{20.11}} min`; b = `mean= {{25.99}} min` | `b - a` |
| 205 | `5.81` | §7.1 table, libc++ int, increment 10^6 to 10^7 | a: data/checks_libs/depth_summary.txt; b: data/checks_libs/depth_summary.txt | a = `mean= {{25.99}} min`; b = `mean= {{31.80}} min` | `b - a` |
| 206 | `19.98` | §7.1 table, libc++ user cmp, mean depth at n = 100000 | data/checks_libs/depth_summary.txt | `mean= {{19.98}} min` |  |
| 207 | `26.04` | §7.1 table, libc++ user cmp, mean depth at n = 1000000 | data/checks_libs/depth_summary.txt | `mean= {{26.04}} min` |  |
| 208 | `31.75` | §7.1 table, libc++ user cmp, mean depth at n = 10000000 | data/checks_libs/depth_summary.txt | `mean= {{31.75}} min` |  |
| 209 | `6.06` | §7.1 table, libc++ user cmp, increment 10^5 to 10^6 | a: data/checks_libs/depth_summary.txt; b: data/checks_libs/depth_summary.txt | a = `mean= {{19.98}} min`; b = `mean= {{26.04}} min` | `b - a` |
| 210 | `5.71` | §7.1 table, libc++ user cmp, increment 10^6 to 10^7 | a: data/checks_libs/depth_summary.txt; b: data/checks_libs/depth_summary.txt | a = `mean= {{26.04}} min`; b = `mean= {{31.75}} min` | `b - a` |
| 211 | `18.27` | §7.1 table, MSVC, mean depth at n = 100000 | data/checks_libs/depth_summary.txt | `mean= {{18.27}} min` |  |
| 212 | `24.00` | §7.1 table, MSVC, mean depth at n = 1000000 | data/checks_libs/depth_summary.txt | `mean= {{24.00}} min` |  |
| 213 | `29.85` | §7.1 table, MSVC, mean depth at n = 10000000 | data/checks_libs/depth_summary.txt | `mean= {{29.85}} min` |  |
| 214 | `5.73` | §7.1 table, MSVC, increment 10^5 to 10^6 | a: data/checks_libs/depth_summary.txt; b: data/checks_libs/depth_summary.txt | a = `mean= {{18.27}} min`; b = `mean= {{24.00}} min` | `b - a` |
| 215 | `5.85` | §7.1 table, MSVC, increment 10^6 to 10^7 | a: data/checks_libs/depth_summary.txt; b: data/checks_libs/depth_summary.txt | a = `mean= {{24.00}} min`; b = `mean= {{29.85}} min` | `b - a` |
| 216 | `25.84` | §7.1 table, libstdc++, mean depth at n = 100000 | data/checks_libs/depth_summary.txt | `mean= {{25.84}} min` |  |
| 217 | `33.17` | §7.1 table, libstdc++, mean depth at n = 1000000 | data/checks_libs/depth_summary.txt | `mean= {{33.17}} min` |  |
| 218 | `40.35` | §7.1 table, libstdc++, mean depth at n = 10000000 | data/checks_libs/depth_summary.txt | `mean= {{40.35}} min` |  |
| 219 | `7.33` | §7.1 table, libstdc++, increment 10^5 to 10^6 | a: data/checks_libs/depth_summary.txt; b: data/checks_libs/depth_summary.txt | a = `mean= {{25.84}} min`; b = `mean= {{33.17}} min` | `b - a` |
| 220 | `7.18` | §7.1 table, libstdc++, increment 10^6 to 10^7 | a: data/checks_libs/depth_summary.txt; b: data/checks_libs/depth_summary.txt | a = `mean= {{33.17}} min`; b = `mean= {{40.35}} min` | `b - a` |
| 221 | `200` | §7.1 (random permutations at n = 100000) | data/checks_libs/depth_summary.txt | `runs={{200}}` |  |
| 222 | `100` | §7.1 (random permutations at n = 1000000) | data/checks_libs/depth_summary.txt | `runs={{100}}` |  |
| 223 | `20` | §7.1 (random permutations at n = 10000000) | data/checks_libs/depth_summary.txt | `runs={{20}}` |  |
| 224 | `4.311070` | §7.1 constants table (ideal_model_constants.py) | numbers/technical_note.tex | `4.311070` |  |
| 225 | `3.192583` | §7.1 constants table (ideal_model_constants.py) | numbers/technical_note.tex | `3.192583` |  |
| 226 | `2.779643` | §7.1 constants table (ideal_model_constants.py) | numbers/technical_note.tex | `2.779643` |  |
| 227 | `2.523166` | §7.1 constants table (ideal_model_constants.py) | numbers/technical_note.tex | `2.523166` |  |
| 228 | `2.988206` | §7.1 constants table (ideal_model_constants.py) | numbers/technical_note.tex | `2.988206` |  |
| 229 | `2.212930` | §7.1 constants table (ideal_model_constants.py) | numbers/technical_note.tex | `2.212930` |  |
| 230 | `1.926702` | §7.1 constants table (ideal_model_constants.py) | numbers/technical_note.tex | `1.926702` |  |
| 231 | `1.748926` | §7.1 constants table (ideal_model_constants.py) | numbers/technical_note.tex | `1.748926` |  |
| 232 | `194{,}328` | §9.1 (inputs with a moved maximum, m = 7, 8, 9) | data/v2/reruns/check_mid_output.txt | `moved cases {{194328}} violations` |  |
| 233 | `33{,}063` | §9.1 (random parameter triples) | data/v2/reruns/check_mid_output.txt | `local bound: cases {{33063}} violations` |  |
| 234 | `0.21` | §9.1 (largest ratio of the two sides) | data/v2/reruns/check_mid_output.txt | `largest ratio pmf/bound {{0.209}}` |  |
| 235 | `1{,}045{,}912{,}608` | §9.1 (partition calls, m = 4..12) | data/v2/summary_counts.txt | `partition calls: {{1045912608}}` |  |
| 236 | `81` | §9.1 (cases (m, p) of the law of c) | data/v2/summary_counts.txt | `cases (m, p): {{81}}` |  |
| 237 | `102` | §9.1 (cells, n = 8..12) | a: data/tree_compare.txt; b: data/tree_compare.txt; c: data/tree_compare.txt; d: data/tree_compare.txt; e: data/tree_compare.txt | a = `n= 8: {{8}} cells`; b = `n= 9: {{12}} cells`; c = `n=10: {{18}} cells`; d = `n=11: {{27}} cells`; e = `n=12: {{37}} cells` | `a+b+c+d+e` |
| 238 | `14.4251(56)` | Table 7, n = 10^5, k = 2, original | data/v2/equal_keys_table.txt | `14.4251 ( 0.0056)` |  |
| 239 | `14.2059(60)` | Table 7, n = 10^5, k = 2, patched | data/v2/equal_keys_table.txt | `14.2059 ( 0.0060)` |  |
| 240 | `0.9848(4)` | Table 7, n = 10^5, k = 2, ratio | r: data/v2/equal_keys_table.txt; sr: data/v2/equal_keys_table.txt | r = `{{0.98481}}    0.00038`; sr = `0.98481    {{0.00038}}` | `(r, sr)` |
| 241 | `0` | Table 7, n = 10^5, k = 2, fallbacks original | data/v2/equal_keys_table.txt | `{{0}}/200     0/200` |  |
| 242 | `0` | Table 7, n = 10^5, k = 2, fallbacks patched | data/v2/equal_keys_table.txt | `0/200     {{0}}/200` |  |
| 243 | `200` | Table 7, n = 10^5, k = 2, inputs | data/v2/equal_keys_table.txt | `100000        2    {{200}}` |  |
| 244 | `2` | Table 7, k = 2 at n = 10^5 | data/v2/equal_keys_table.txt | `100000        {{2}}    200` |  |
| 245 | `14.7076(195)` | Table 7, n = 10^5, k = 4, original | data/v2/equal_keys_table.txt | `14.7076 ( 0.0195)` |  |
| 246 | `14.5344(169)` | Table 7, n = 10^5, k = 4, patched | data/v2/equal_keys_table.txt | `14.5344 ( 0.0169)` |  |
| 247 | `0.9882(9)` | Table 7, n = 10^5, k = 4, ratio | r: data/v2/equal_keys_table.txt; sr: data/v2/equal_keys_table.txt | r = `{{0.98822}}    0.00086`; sr = `0.98822    {{0.00086}}` | `(r, sr)` |
| 248 | `0` | Table 7, n = 10^5, k = 4, fallbacks original | data/v2/equal_keys_table.txt | `{{0}}/200     0/200` |  |
| 249 | `0` | Table 7, n = 10^5, k = 4, fallbacks patched | data/v2/equal_keys_table.txt | `0/200     {{0}}/200` |  |
| 250 | `200` | Table 7, n = 10^5, k = 4, inputs | data/v2/equal_keys_table.txt | `100000        4    {{200}}` |  |
| 251 | `4` | Table 7, k = 4 at n = 10^5 | data/v2/equal_keys_table.txt | `100000        {{4}}    200` |  |
| 252 | `15.1090(204)` | Table 7, n = 10^5, k = 16, original | data/v2/equal_keys_table.txt | `15.1090 ( 0.0204)` |  |
| 253 | `14.8626(201)` | Table 7, n = 10^5, k = 16, patched | data/v2/equal_keys_table.txt | `14.8626 ( 0.0201)` |  |
| 254 | `0.9837(10)` | Table 7, n = 10^5, k = 16, ratio | r: data/v2/equal_keys_table.txt; sr: data/v2/equal_keys_table.txt | r = `{{0.98369}}    0.00095`; sr = `0.98369    {{0.00095}}` | `(r, sr)` |
| 255 | `0` | Table 7, n = 10^5, k = 16, fallbacks original | data/v2/equal_keys_table.txt | `{{0}}/200     0/200` |  |
| 256 | `0` | Table 7, n = 10^5, k = 16, fallbacks patched | data/v2/equal_keys_table.txt | `0/200     {{0}}/200` |  |
| 257 | `200` | Table 7, n = 10^5, k = 16, inputs | data/v2/equal_keys_table.txt | `100000       16    {{200}}` |  |
| 258 | `16` | Table 7, k = 16 at n = 10^5 | data/v2/equal_keys_table.txt | `100000       {{16}}    200` |  |
| 259 | `16.0014(255)` | Table 7, n = 10^5, k = 256, original | data/v2/equal_keys_table.txt | `16.0014 ( 0.0255)` |  |
| 260 | `15.6292(235)` | Table 7, n = 10^5, k = 256, patched | data/v2/equal_keys_table.txt | `15.6292 ( 0.0235)` |  |
| 261 | `0.9767(12)` | Table 7, n = 10^5, k = 256, ratio | r: data/v2/equal_keys_table.txt; sr: data/v2/equal_keys_table.txt | r = `{{0.97674}}    0.00118`; sr = `0.97674    {{0.00118}}` | `(r, sr)` |
| 262 | `0` | Table 7, n = 10^5, k = 256, fallbacks original | data/v2/equal_keys_table.txt | `{{0}}/200     0/200` |  |
| 263 | `0` | Table 7, n = 10^5, k = 256, fallbacks patched | data/v2/equal_keys_table.txt | `0/200     {{0}}/200` |  |
| 264 | `200` | Table 7, n = 10^5, k = 256, inputs | data/v2/equal_keys_table.txt | `100000      256    {{200}}` |  |
| 265 | `256` | Table 7, k = 256 at n = 10^5 | data/v2/equal_keys_table.txt | `100000      {{256}}    200` |  |
| 266 | `17.5985(282)` | Table 7, n = 10^5, k = 4096, original | data/v2/equal_keys_table.txt | `17.5985 ( 0.0282)` |  |
| 267 | `16.9281(233)` | Table 7, n = 10^5, k = 4096, patched | data/v2/equal_keys_table.txt | `16.9281 ( 0.0233)` |  |
| 268 | `0.9619(13)` | Table 7, n = 10^5, k = 4096, ratio | r: data/v2/equal_keys_table.txt; sr: data/v2/equal_keys_table.txt | r = `{{0.96191}}    0.00128`; sr = `0.96191    {{0.00128}}` | `(r, sr)` |
| 269 | `0` | Table 7, n = 10^5, k = 4096, fallbacks original | data/v2/equal_keys_table.txt | `{{0}}/200     0/200` |  |
| 270 | `0` | Table 7, n = 10^5, k = 4096, fallbacks patched | data/v2/equal_keys_table.txt | `0/200     {{0}}/200` |  |
| 271 | `200` | Table 7, n = 10^5, k = 4096, inputs | data/v2/equal_keys_table.txt | `100000     4096    {{200}}` |  |
| 272 | `4096` | Table 7, k = 4096 at n = 10^5 | data/v2/equal_keys_table.txt | `100000     {{4096}}    200` |  |
| 273 | `17.9461(264)` | Table 7, n = 10^5, k = 6250, original | data/v2/equal_keys_table.txt | `17.9461 ( 0.0264)` |  |
| 274 | `17.2928(230)` | Table 7, n = 10^5, k = 6250, patched | data/v2/equal_keys_table.txt | `17.2928 ( 0.0230)` |  |
| 275 | `0.9636(11)` | Table 7, n = 10^5, k = 6250, ratio | r: data/v2/equal_keys_table.txt; sr: data/v2/equal_keys_table.txt | r = `{{0.96360}}    0.00112`; sr = `0.96360    {{0.00112}}` | `(r, sr)` |
| 276 | `0` | Table 7, n = 10^5, k = 6250, fallbacks original | data/v2/equal_keys_table.txt | `{{0}}/200     0/200` |  |
| 277 | `0` | Table 7, n = 10^5, k = 6250, fallbacks patched | data/v2/equal_keys_table.txt | `0/200     {{0}}/200` |  |
| 278 | `200` | Table 7, n = 10^5, k = 6250, inputs | data/v2/equal_keys_table.txt | `100000     6250    {{200}}` |  |
| 279 | `6250` | Table 7, k = 6250 at n = 10^5 | data/v2/equal_keys_table.txt | `100000     {{6250}}    200` |  |
| 280 | `20.0433(262)` | Table 7, n = 10^5, k = distinct, original | data/v2/equal_keys_table.txt | `20.0433 ( 0.0262)` |  |
| 281 | `19.0618(256)` | Table 7, n = 10^5, k = distinct, patched | data/v2/equal_keys_table.txt | `19.0618 ( 0.0256)` |  |
| 282 | `0.9510(10)` | Table 7, n = 10^5, k = distinct, ratio | r: data/v2/equal_keys_table.txt; sr: data/v2/equal_keys_table.txt | r = `{{0.95103}}    0.00102`; sr = `0.95103    {{0.00102}}` | `(r, sr)` |
| 283 | `0` | Table 7, n = 10^5, k = distinct, fallbacks original | data/v2/equal_keys_table.txt | `{{0}}/200     0/200` |  |
| 284 | `0` | Table 7, n = 10^5, k = distinct, fallbacks patched | data/v2/equal_keys_table.txt | `0/200     {{0}}/200` |  |
| 285 | `200` | Table 7, n = 10^5, k = distinct, inputs | data/v2/equal_keys_table.txt | `100000 distinct    {{200}}` |  |
| 286 | `17.9659(199)` | Table 7, n = 10^6, k = 2, original | data/v2/equal_keys_table.txt | `17.9659 ( 0.0199)` |  |
| 287 | `17.6960(50)` | Table 7, n = 10^6, k = 2, patched | data/v2/equal_keys_table.txt | `17.6960 ( 0.0050)` |  |
| 288 | `0.9850(10)` | Table 7, n = 10^6, k = 2, ratio | r: data/v2/equal_keys_table.txt; sr: data/v2/equal_keys_table.txt | r = `{{0.98497}}    0.00104`; sr = `0.98497    {{0.00104}}` | `(r, sr)` |
| 289 | `0` | Table 7, n = 10^6, k = 2, fallbacks original | data/v2/equal_keys_table.txt | `{{0}}/40      0/40` |  |
| 290 | `0` | Table 7, n = 10^6, k = 2, fallbacks patched | data/v2/equal_keys_table.txt | `0/40      {{0}}/40` |  |
| 291 | `40` | Table 7, n = 10^6, k = 2, inputs | data/v2/equal_keys_table.txt | `1000000        2     {{40}}` |  |
| 292 | `2` | Table 7, k = 2 at n = 10^6 | data/v2/equal_keys_table.txt | `1000000        {{2}}     40` |  |
| 293 | `18.1755(308)` | Table 7, n = 10^6, k = 4, original | data/v2/equal_keys_table.txt | `18.1755 ( 0.0308)` |  |
| 294 | `17.9432(314)` | Table 7, n = 10^6, k = 4, patched | data/v2/equal_keys_table.txt | `17.9432 ( 0.0314)` |  |
| 295 | `0.9872(11)` | Table 7, n = 10^6, k = 4, ratio | r: data/v2/equal_keys_table.txt; sr: data/v2/equal_keys_table.txt | r = `{{0.98722}}    0.00111`; sr = `0.98722    {{0.00111}}` | `(r, sr)` |
| 296 | `0` | Table 7, n = 10^6, k = 4, fallbacks original | data/v2/equal_keys_table.txt | `{{0}}/40      0/40` |  |
| 297 | `0` | Table 7, n = 10^6, k = 4, fallbacks patched | data/v2/equal_keys_table.txt | `0/40      {{0}}/40` |  |
| 298 | `40` | Table 7, n = 10^6, k = 4, inputs | data/v2/equal_keys_table.txt | `1000000        4     {{40}}` |  |
| 299 | `4` | Table 7, k = 4 at n = 10^6 | data/v2/equal_keys_table.txt | `1000000        {{4}}     40` |  |
| 300 | `18.4990(400)` | Table 7, n = 10^6, k = 16, original | data/v2/equal_keys_table.txt | `18.4990 ( 0.0400)` |  |
| 301 | `18.2435(409)` | Table 7, n = 10^6, k = 16, patched | data/v2/equal_keys_table.txt | `18.2435 ( 0.0409)` |  |
| 302 | `0.9862(15)` | Table 7, n = 10^6, k = 16, ratio | r: data/v2/equal_keys_table.txt; sr: data/v2/equal_keys_table.txt | r = `{{0.98619}}    0.00145`; sr = `0.98619    {{0.00145}}` | `(r, sr)` |
| 303 | `0` | Table 7, n = 10^6, k = 16, fallbacks original | data/v2/equal_keys_table.txt | `{{0}}/40      0/40` |  |
| 304 | `0` | Table 7, n = 10^6, k = 16, fallbacks patched | data/v2/equal_keys_table.txt | `0/40      {{0}}/40` |  |
| 305 | `40` | Table 7, n = 10^6, k = 16, inputs | data/v2/equal_keys_table.txt | `1000000       16     {{40}}` |  |
| 306 | `16` | Table 7, k = 16 at n = 10^6 | data/v2/equal_keys_table.txt | `1000000       {{16}}     40` |  |
| 307 | `19.3211(519)` | Table 7, n = 10^6, k = 256, original | data/v2/equal_keys_table.txt | `19.3211 ( 0.0519)` |  |
| 308 | `18.9910(471)` | Table 7, n = 10^6, k = 256, patched | data/v2/equal_keys_table.txt | `18.9910 ( 0.0471)` |  |
| 309 | `0.9829(26)` | Table 7, n = 10^6, k = 256, ratio | r: data/v2/equal_keys_table.txt; sr: data/v2/equal_keys_table.txt | r = `{{0.98291}}    0.00258`; sr = `0.98291    {{0.00258}}` | `(r, sr)` |
| 310 | `0` | Table 7, n = 10^6, k = 256, fallbacks original | data/v2/equal_keys_table.txt | `{{0}}/40      0/40` |  |
| 311 | `0` | Table 7, n = 10^6, k = 256, fallbacks patched | data/v2/equal_keys_table.txt | `0/40      {{0}}/40` |  |
| 312 | `40` | Table 7, n = 10^6, k = 256, inputs | data/v2/equal_keys_table.txt | `1000000      256     {{40}}` |  |
| 313 | `256` | Table 7, k = 256 at n = 10^6 | data/v2/equal_keys_table.txt | `1000000      {{256}}     40` |  |
| 314 | `20.2744(477)` | Table 7, n = 10^6, k = 4096, original | data/v2/equal_keys_table.txt | `20.2744 ( 0.0477)` |  |
| 315 | `19.7424(437)` | Table 7, n = 10^6, k = 4096, patched | data/v2/equal_keys_table.txt | `19.7424 ( 0.0437)` |  |
| 316 | `0.9738(21)` | Table 7, n = 10^6, k = 4096, ratio | r: data/v2/equal_keys_table.txt; sr: data/v2/equal_keys_table.txt | r = `{{0.97376}}    0.00209`; sr = `0.97376    {{0.00209}}` | `(r, sr)` |
| 317 | `0` | Table 7, n = 10^6, k = 4096, fallbacks original | data/v2/equal_keys_table.txt | `{{0}}/40      0/40` |  |
| 318 | `0` | Table 7, n = 10^6, k = 4096, fallbacks patched | data/v2/equal_keys_table.txt | `0/40      {{0}}/40` |  |
| 319 | `40` | Table 7, n = 10^6, k = 4096, inputs | data/v2/equal_keys_table.txt | `1000000     4096     {{40}}` |  |
| 320 | `4096` | Table 7, k = 4096 at n = 10^6 | data/v2/equal_keys_table.txt | `1000000     {{4096}}     40` |  |
| 321 | `21.9714(518)` | Table 7, n = 10^6, k = 62500, original | data/v2/equal_keys_table.txt | `21.9714 ( 0.0518)` |  |
| 322 | `21.1341(478)` | Table 7, n = 10^6, k = 62500, patched | data/v2/equal_keys_table.txt | `21.1341 ( 0.0478)` |  |
| 323 | `0.9619(18)` | Table 7, n = 10^6, k = 62500, ratio | r: data/v2/equal_keys_table.txt; sr: data/v2/equal_keys_table.txt | r = `{{0.96189}}    0.00178`; sr = `0.96189    {{0.00178}}` | `(r, sr)` |
| 324 | `0` | Table 7, n = 10^6, k = 62500, fallbacks original | data/v2/equal_keys_table.txt | `{{0}}/40      0/40` |  |
| 325 | `0` | Table 7, n = 10^6, k = 62500, fallbacks patched | data/v2/equal_keys_table.txt | `0/40      {{0}}/40` |  |
| 326 | `40` | Table 7, n = 10^6, k = 62500, inputs | data/v2/equal_keys_table.txt | `1000000    62500     {{40}}` |  |
| 327 | `62500` | Table 7, k = 62500 at n = 10^6 | data/v2/equal_keys_table.txt | `1000000    {{62500}}     40` |  |
| 328 | `24.1041(540)` | Table 7, n = 10^6, k = distinct, original | data/v2/equal_keys_table.txt | `24.1041 ( 0.0540)` |  |
| 329 | `22.9927(513)` | Table 7, n = 10^6, k = distinct, patched | data/v2/equal_keys_table.txt | `22.9927 ( 0.0513)` |  |
| 330 | `0.9539(21)` | Table 7, n = 10^6, k = distinct, ratio | r: data/v2/equal_keys_table.txt; sr: data/v2/equal_keys_table.txt | r = `{{0.95389}}    0.00209`; sr = `0.95389    {{0.00209}}` | `(r, sr)` |
| 331 | `0` | Table 7, n = 10^6, k = distinct, fallbacks original | data/v2/equal_keys_table.txt | `{{0}}/40      0/40` |  |
| 332 | `0` | Table 7, n = 10^6, k = distinct, fallbacks patched | data/v2/equal_keys_table.txt | `0/40      {{0}}/40` |  |
| 333 | `40` | Table 7, n = 10^6, k = distinct, inputs | data/v2/equal_keys_table.txt | `1000000 distinct     {{40}}` |  |
| 334 | `200` | §10 (inputs at n = 10^5) | data/v2/equal_keys_table.txt | `100000        2    {{200}}` |  |
| 335 | `40` | §10 (inputs at n = 10^6) | data/v2/equal_keys_table.txt | `1000000        2     {{40}}` |  |
| 336 | `$4.6$--$4.9` | §9.4 (gain with distinct keys, percent) | a: data/v2/equal_keys_table.txt; b: data/v2/equal_keys_table.txt | a = `{{0.95389}}`; b = `{{0.95103}}` | `(100*(1-a), 100*(1-b))` |
| 337 | `$1.2$--$1.6` | §9.4 (gain for k <= 16, smallest and largest of the six rows, percent) | a: data/v2/equal_keys_table.txt; b: data/v2/equal_keys_table.txt; c: data/v2/equal_keys_table.txt; d: data/v2/equal_keys_table.txt; e: data/v2/equal_keys_table.txt; f: data/v2/equal_keys_table.txt | a = `0.98481`; b = `0.98822`; c = `0.98369`; d = `0.98497`; e = `0.98722`; f = `0.98619` | `(100*(1-max(a,b,c,d,e,f)), 100*(1-min(a,b,c,d,e,f)))` |
| 338 | `1{,}680` | §9.4 (inputs in total) | a: data/v2/equal_keys_table.txt; b: data/v2/equal_keys_table.txt | a = `100000        2    {{200}}`; b = `1000000        2     {{40}}` | `7*a + 7*b` |
| 339 | `20.0433` | §10 (original, random, n = 10^5) | data/v2/equal_keys_table.txt | `20.0433` |  |
| 340 | `19.0618` | §10 (patched, random, n = 10^5) | data/v2/equal_keys_table.txt | `19.0618` |  |
| 341 | `24.1041` | §10 (original, random, n = 10^6) | data/v2/equal_keys_table.txt | `24.1041` |  |
| 342 | `22.9927` | §10 (patched, random, n = 10^6) | data/v2/equal_keys_table.txt | `22.9927` |  |
| 343 | `4.9` | §10 (fewer comparisons, n = 10^5, percent) | o: data/v2/equal_keys_table.txt; p: data/v2/equal_keys_table.txt | o = `20.0433`; p = `19.0618` | `100*(1-p/o)` |
| 344 | `4.6` | §10 (fewer comparisons, n = 10^6, percent) | o: data/v2/equal_keys_table.txt; p: data/v2/equal_keys_table.txt | o = `24.1041`; p = `22.9927` | `100*(1-p/o)` |
| 345 | `0.3768` | Table 9, int32 random n = 10^4, original, median | data/v2/timing_output.md | `{{0.3768}} [0.3732, 0.3809]` |  |
| 346 | `0.3732` | Table 9, int32 random n = 10^4, original, lower quartile | data/v2/timing_output.md | `0.3768 [{{0.3732}}, 0.3809]` |  |
| 347 | `0.3809` | Table 9, int32 random n = 10^4, original, upper quartile | data/v2/timing_output.md | `0.3768 [0.3732, {{0.3809}}]` |  |
| 348 | `0.3574` | Table 9, int32 random n = 10^4, patched, median | data/v2/timing_output.md | `{{0.3574}} [0.3542, 0.3606]` |  |
| 349 | `0.3542` | Table 9, int32 random n = 10^4, patched, lower quartile | data/v2/timing_output.md | `0.3574 [{{0.3542}}, 0.3606]` |  |
| 350 | `0.3606` | Table 9, int32 random n = 10^4, patched, upper quartile | data/v2/timing_output.md | `0.3574 [0.3542, {{0.3606}}]` |  |
| 351 | `0.9484` | Table 9, int32 random n = 10^4, patched/original, ratio of medians | data/v2/timing_output.md | `{{0.9484}} [0.9455, 0.9509]` |  |
| 352 | `0.9455` | Table 9, int32 random n = 10^4, patched/original, lower 95% bound | data/v2/timing_output.md | `0.9484 [{{0.9455}}, 0.9509]` |  |
| 353 | `0.9509` | Table 9, int32 random n = 10^4, patched/original, upper 95% bound | data/v2/timing_output.md | `0.9484 [0.9455, {{0.9509}}]` |  |
| 354 | `0.07391` | Table 9, int32 ascending n = 10^4, original, median | data/v2/timing_output.md | `{{0.07391}} [0.07374, 0.07402]` |  |
| 355 | `0.07374` | Table 9, int32 ascending n = 10^4, original, lower quartile | data/v2/timing_output.md | `0.07391 [{{0.07374}}, 0.07402]` |  |
| 356 | `0.07402` | Table 9, int32 ascending n = 10^4, original, upper quartile | data/v2/timing_output.md | `0.07391 [0.07374, {{0.07402}}]` |  |
| 357 | `0.04126` | Table 9, int32 ascending n = 10^4, patched, median | data/v2/timing_output.md | `{{0.04126}} [0.04125, 0.04143]` |  |
| 358 | `0.04125` | Table 9, int32 ascending n = 10^4, patched, lower quartile | data/v2/timing_output.md | `0.04126 [{{0.04125}}, 0.04143]` |  |
| 359 | `0.04143` | Table 9, int32 ascending n = 10^4, patched, upper quartile | data/v2/timing_output.md | `0.04126 [0.04125, {{0.04143}}]` |  |
| 360 | `0.5582` | Table 9, int32 ascending n = 10^4, patched/original, ratio of medians | data/v2/timing_output.md | `{{0.5582}} [0.5581, 0.5585]` |  |
| 361 | `0.5581` | Table 9, int32 ascending n = 10^4, patched/original, lower 95% bound | data/v2/timing_output.md | `0.5582 [{{0.5581}}, 0.5585]` |  |
| 362 | `0.5585` | Table 9, int32 ascending n = 10^4, patched/original, upper 95% bound | data/v2/timing_output.md | `0.5582 [0.5581, {{0.5585}}]` |  |
| 363 | `0.05494` | Table 9, int32 descending n = 10^4, original, median | data/v2/timing_output.md | `{{0.05494}} [0.05489, 0.055]` |  |
| 364 | `0.05489` | Table 9, int32 descending n = 10^4, original, lower quartile | data/v2/timing_output.md | `0.05494 [{{0.05489}}, 0.055]` |  |
| 365 | `0.055` | Table 9, int32 descending n = 10^4, original, upper quartile | data/v2/timing_output.md | `0.05494 [0.05489, {{0.055}}]` |  |
| 366 | `0.0458` | Table 9, int32 descending n = 10^4, patched, median | data/v2/timing_output.md | `{{0.0458}} [0.04574, 0.04598]` |  |
| 367 | `0.04574` | Table 9, int32 descending n = 10^4, patched, lower quartile | data/v2/timing_output.md | `0.0458 [{{0.04574}}, 0.04598]` |  |
| 368 | `0.04598` | Table 9, int32 descending n = 10^4, patched, upper quartile | data/v2/timing_output.md | `0.0458 [0.04574, {{0.04598}}]` |  |
| 369 | `0.8335` | Table 9, int32 descending n = 10^4, patched/original, ratio of medians | data/v2/timing_output.md | `{{0.8335}} [0.8330, 0.8339]` |  |
| 370 | `0.8330` | Table 9, int32 descending n = 10^4, patched/original, lower 95% bound | data/v2/timing_output.md | `0.8335 [{{0.8330}}, 0.8339]` |  |
| 371 | `0.8339` | Table 9, int32 descending n = 10^4, patched/original, upper 95% bound | data/v2/timing_output.md | `0.8335 [0.8330, {{0.8339}}]` |  |
| 372 | `4.69` | Table 9, int32 random n = 10^5, original, median | data/v2/timing_output.md | `{{4.69}} [4.658, 4.724]` |  |
| 373 | `4.658` | Table 9, int32 random n = 10^5, original, lower quartile | data/v2/timing_output.md | `4.69 [{{4.658}}, 4.724]` |  |
| 374 | `4.724` | Table 9, int32 random n = 10^5, original, upper quartile | data/v2/timing_output.md | `4.69 [4.658, {{4.724}}]` |  |
| 375 | `4.46` | Table 9, int32 random n = 10^5, patched, median | data/v2/timing_output.md | `{{4.46}} [4.426, 4.492]` |  |
| 376 | `4.426` | Table 9, int32 random n = 10^5, patched, lower quartile | data/v2/timing_output.md | `4.46 [{{4.426}}, 4.492]` |  |
| 377 | `4.492` | Table 9, int32 random n = 10^5, patched, upper quartile | data/v2/timing_output.md | `4.46 [4.426, {{4.492}}]` |  |
| 378 | `0.9508` | Table 9, int32 random n = 10^5, patched/original, ratio of medians | data/v2/timing_output.md | `{{0.9508}} [0.9489, 0.9531]` |  |
| 379 | `0.9489` | Table 9, int32 random n = 10^5, patched/original, lower 95% bound | data/v2/timing_output.md | `0.9508 [{{0.9489}}, 0.9531]` |  |
| 380 | `0.9531` | Table 9, int32 random n = 10^5, patched/original, upper 95% bound | data/v2/timing_output.md | `0.9508 [0.9489, {{0.9531}}]` |  |
| 381 | `0.8793` | Table 9, int32 ascending n = 10^5, original, median | data/v2/timing_output.md | `{{0.8793}} [0.8759, 0.8835]` |  |
| 382 | `0.8759` | Table 9, int32 ascending n = 10^5, original, lower quartile | data/v2/timing_output.md | `0.8793 [{{0.8759}}, 0.8835]` |  |
| 383 | `0.8835` | Table 9, int32 ascending n = 10^5, original, upper quartile | data/v2/timing_output.md | `0.8793 [0.8759, {{0.8835}}]` |  |
| 384 | `0.4677` | Table 9, int32 ascending n = 10^5, patched, median | data/v2/timing_output.md | `{{0.4677}} [0.4644, 0.4702]` |  |
| 385 | `0.4644` | Table 9, int32 ascending n = 10^5, patched, lower quartile | data/v2/timing_output.md | `0.4677 [{{0.4644}}, 0.4702]` |  |
| 386 | `0.4702` | Table 9, int32 ascending n = 10^5, patched, upper quartile | data/v2/timing_output.md | `0.4677 [0.4644, {{0.4702}}]` |  |
| 387 | `0.5319` | Table 9, int32 ascending n = 10^5, patched/original, ratio of medians | data/v2/timing_output.md | `{{0.5319}} [0.5308, 0.5329]` |  |
| 388 | `0.5308` | Table 9, int32 ascending n = 10^5, patched/original, lower 95% bound | data/v2/timing_output.md | `0.5319 [{{0.5308}}, 0.5329]` |  |
| 389 | `0.5329` | Table 9, int32 ascending n = 10^5, patched/original, upper 95% bound | data/v2/timing_output.md | `0.5319 [0.5308, {{0.5329}}]` |  |
| 390 | `0.67` | Table 9, int32 descending n = 10^5, original, median | data/v2/timing_output.md | `{{0.67}} [0.6665, 0.6744]` |  |
| 391 | `0.6665` | Table 9, int32 descending n = 10^5, original, lower quartile | data/v2/timing_output.md | `0.67 [{{0.6665}}, 0.6744]` |  |
| 392 | `0.6744` | Table 9, int32 descending n = 10^5, original, upper quartile | data/v2/timing_output.md | `0.67 [0.6665, {{0.6744}}]` |  |
| 393 | `0.5378` | Table 9, int32 descending n = 10^5, patched, median | data/v2/timing_output.md | `{{0.5378}} [0.5354, 0.5418]` |  |
| 394 | `0.5354` | Table 9, int32 descending n = 10^5, patched, lower quartile | data/v2/timing_output.md | `0.5378 [{{0.5354}}, 0.5418]` |  |
| 395 | `0.5418` | Table 9, int32 descending n = 10^5, patched, upper quartile | data/v2/timing_output.md | `0.5378 [0.5354, {{0.5418}}]` |  |
| 396 | `0.8028` | Table 9, int32 descending n = 10^5, patched/original, ratio of medians | data/v2/timing_output.md | `{{0.8028}} [0.8009, 0.8045]` |  |
| 397 | `0.8009` | Table 9, int32 descending n = 10^5, patched/original, lower 95% bound | data/v2/timing_output.md | `0.8028 [{{0.8009}}, 0.8045]` |  |
| 398 | `0.8045` | Table 9, int32 descending n = 10^5, patched/original, upper 95% bound | data/v2/timing_output.md | `0.8028 [0.8009, {{0.8045}}]` |  |
| 399 | `55.91` | Table 9, int32 random n = 10^6, original, median | data/v2/timing_output.md | `{{55.91}} [55.46, 56.25]` |  |
| 400 | `55.46` | Table 9, int32 random n = 10^6, original, lower quartile | data/v2/timing_output.md | `55.91 [{{55.46}}, 56.25]` |  |
| 401 | `56.25` | Table 9, int32 random n = 10^6, original, upper quartile | data/v2/timing_output.md | `55.91 [55.46, {{56.25}}]` |  |
| 402 | `53.16` | Table 9, int32 random n = 10^6, patched, median | data/v2/timing_output.md | `{{53.16}} [52.79, 53.51]` |  |
| 403 | `52.79` | Table 9, int32 random n = 10^6, patched, lower quartile | data/v2/timing_output.md | `53.16 [{{52.79}}, 53.51]` |  |
| 404 | `53.51` | Table 9, int32 random n = 10^6, patched, upper quartile | data/v2/timing_output.md | `53.16 [52.79, {{53.51}}]` |  |
| 405 | `0.9509` | Table 9, int32 random n = 10^6, patched/original, ratio of medians | data/v2/timing_output.md | `{{0.9509}} [0.9490, 0.9532]` |  |
| 406 | `0.9490` | Table 9, int32 random n = 10^6, patched/original, lower 95% bound | data/v2/timing_output.md | `0.9509 [{{0.9490}}, 0.9532]` |  |
| 407 | `0.9532` | Table 9, int32 random n = 10^6, patched/original, upper 95% bound | data/v2/timing_output.md | `0.9509 [0.9490, {{0.9532}}]` |  |
| 408 | `10.21` | Table 9, int32 ascending n = 10^6, original, median | data/v2/timing_output.md | `{{10.21}} [10.19, 10.23]` |  |
| 409 | `10.19` | Table 9, int32 ascending n = 10^6, original, lower quartile | data/v2/timing_output.md | `10.21 [{{10.19}}, 10.23]` |  |
| 410 | `10.23` | Table 9, int32 ascending n = 10^6, original, upper quartile | data/v2/timing_output.md | `10.21 [10.19, {{10.23}}]` |  |
| 411 | `5.497` | Table 9, int32 ascending n = 10^6, patched, median | data/v2/timing_output.md | `{{5.497}} [5.484, 5.508]` |  |
| 412 | `5.484` | Table 9, int32 ascending n = 10^6, patched, lower quartile | data/v2/timing_output.md | `5.497 [{{5.484}}, 5.508]` |  |
| 413 | `5.508` | Table 9, int32 ascending n = 10^6, patched, upper quartile | data/v2/timing_output.md | `5.497 [5.484, {{5.508}}]` |  |
| 414 | `0.5383` | Table 9, int32 ascending n = 10^6, patched/original, ratio of medians | data/v2/timing_output.md | `{{0.5383}} [0.5378, 0.5388]` |  |
| 415 | `0.5378` | Table 9, int32 ascending n = 10^6, patched/original, lower 95% bound | data/v2/timing_output.md | `0.5383 [{{0.5378}}, 0.5388]` |  |
| 416 | `0.5388` | Table 9, int32 ascending n = 10^6, patched/original, upper 95% bound | data/v2/timing_output.md | `0.5383 [0.5378, {{0.5388}}]` |  |
| 417 | `7.717` | Table 9, int32 descending n = 10^6, original, median | data/v2/timing_output.md | `{{7.717}} [7.697, 7.744]` |  |
| 418 | `7.697` | Table 9, int32 descending n = 10^6, original, lower quartile | data/v2/timing_output.md | `7.717 [{{7.697}}, 7.744]` |  |
| 419 | `7.744` | Table 9, int32 descending n = 10^6, original, upper quartile | data/v2/timing_output.md | `7.717 [7.697, {{7.744}}]` |  |
| 420 | `6.207` | Table 9, int32 descending n = 10^6, patched, median | data/v2/timing_output.md | `{{6.207}} [6.173, 10.2]` |  |
| 421 | `6.173` | Table 9, int32 descending n = 10^6, patched, lower quartile | data/v2/timing_output.md | `6.207 [{{6.173}}, 10.2]` |  |
| 422 | `10.2` | Table 9, int32 descending n = 10^6, patched, upper quartile | data/v2/timing_output.md | `6.207 [6.173, {{10.2}}]` |  |
| 423 | `0.8043` | Table 9, int32 descending n = 10^6, patched/original, ratio of medians | data/v2/timing_output.md | `{{0.8043}} [0.8029, 0.8060]` |  |
| 424 | `0.8029` | Table 9, int32 descending n = 10^6, patched/original, lower 95% bound | data/v2/timing_output.md | `0.8043 [{{0.8029}}, 0.8060]` |  |
| 425 | `0.8060` | Table 9, int32 descending n = 10^6, patched/original, upper 95% bound | data/v2/timing_output.md | `0.8043 [0.8029, {{0.8060}}]` |  |
| 426 | `0.3814` | Table 9, uint64 random n = 10^4, original, median | data/v2/timing_output.md | `{{0.3814}} [0.3779, 0.3846]` |  |
| 427 | `0.3779` | Table 9, uint64 random n = 10^4, original, lower quartile | data/v2/timing_output.md | `0.3814 [{{0.3779}}, 0.3846]` |  |
| 428 | `0.3846` | Table 9, uint64 random n = 10^4, original, upper quartile | data/v2/timing_output.md | `0.3814 [0.3779, {{0.3846}}]` |  |
| 429 | `0.3673` | Table 9, uint64 random n = 10^4, patched, median | data/v2/timing_output.md | `{{0.3673}} [0.3642, 0.3701]` |  |
| 430 | `0.3642` | Table 9, uint64 random n = 10^4, patched, lower quartile | data/v2/timing_output.md | `0.3673 [{{0.3642}}, 0.3701]` |  |
| 431 | `0.3701` | Table 9, uint64 random n = 10^4, patched, upper quartile | data/v2/timing_output.md | `0.3673 [0.3642, {{0.3701}}]` |  |
| 432 | `0.9630` | Table 9, uint64 random n = 10^4, patched/original, ratio of medians | data/v2/timing_output.md | `{{0.9630}} [0.9611, 0.9653]` |  |
| 433 | `0.9611` | Table 9, uint64 random n = 10^4, patched/original, lower 95% bound | data/v2/timing_output.md | `0.9630 [{{0.9611}}, 0.9653]` |  |
| 434 | `0.9653` | Table 9, uint64 random n = 10^4, patched/original, upper 95% bound | data/v2/timing_output.md | `0.9630 [0.9611, {{0.9653}}]` |  |
| 435 | `0.06489` | Table 9, uint64 ascending n = 10^4, original, median | data/v2/timing_output.md | `{{0.06489}} [0.06472, 0.06529]` |  |
| 436 | `0.06472` | Table 9, uint64 ascending n = 10^4, original, lower quartile | data/v2/timing_output.md | `0.06489 [{{0.06472}}, 0.06529]` |  |
| 437 | `0.06529` | Table 9, uint64 ascending n = 10^4, original, upper quartile | data/v2/timing_output.md | `0.06489 [0.06472, {{0.06529}}]` |  |
| 438 | `0.04482` | Table 9, uint64 ascending n = 10^4, patched, median | data/v2/timing_output.md | `{{0.04482}} [0.04432, 0.04502]` |  |
| 439 | `0.04432` | Table 9, uint64 ascending n = 10^4, patched, lower quartile | data/v2/timing_output.md | `0.04482 [{{0.04432}}, 0.04502]` |  |
| 440 | `0.04502` | Table 9, uint64 ascending n = 10^4, patched, upper quartile | data/v2/timing_output.md | `0.04482 [0.04432, {{0.04502}}]` |  |
| 441 | `0.6908` | Table 9, uint64 ascending n = 10^4, patched/original, ratio of medians | data/v2/timing_output.md | `{{0.6908}} [0.6884, 0.6917]` |  |
| 442 | `0.6884` | Table 9, uint64 ascending n = 10^4, patched/original, lower 95% bound | data/v2/timing_output.md | `0.6908 [{{0.6884}}, 0.6917]` |  |
| 443 | `0.6917` | Table 9, uint64 ascending n = 10^4, patched/original, upper 95% bound | data/v2/timing_output.md | `0.6908 [0.6884, {{0.6917}}]` |  |
| 444 | `0.04756` | Table 9, uint64 descending n = 10^4, original, median | data/v2/timing_output.md | `{{0.04756}} [0.04741, 0.04778]` |  |
| 445 | `0.04741` | Table 9, uint64 descending n = 10^4, original, lower quartile | data/v2/timing_output.md | `0.04756 [{{0.04741}}, 0.04778]` |  |
| 446 | `0.04778` | Table 9, uint64 descending n = 10^4, original, upper quartile | data/v2/timing_output.md | `0.04756 [0.04741, {{0.04778}}]` |  |
| 447 | `0.04894` | Table 9, uint64 descending n = 10^4, patched, median | data/v2/timing_output.md | `{{0.04894}} [0.04888, 0.04902]` |  |
| 448 | `0.04888` | Table 9, uint64 descending n = 10^4, patched, lower quartile | data/v2/timing_output.md | `0.04894 [{{0.04888}}, 0.04902]` |  |
| 449 | `0.04902` | Table 9, uint64 descending n = 10^4, patched, upper quartile | data/v2/timing_output.md | `0.04894 [0.04888, {{0.04902}}]` |  |
| 450 | `1.0291` | Table 9, uint64 descending n = 10^4, patched/original, ratio of medians | data/v2/timing_output.md | `{{1.0291}} [1.0278, 1.0299]` |  |
| 451 | `1.0278` | Table 9, uint64 descending n = 10^4, patched/original, lower 95% bound | data/v2/timing_output.md | `1.0291 [{{1.0278}}, 1.0299]` |  |
| 452 | `1.0299` | Table 9, uint64 descending n = 10^4, patched/original, upper 95% bound | data/v2/timing_output.md | `1.0291 [1.0278, {{1.0299}}]` |  |
| 453 | `4.699` | Table 9, uint64 random n = 10^5, original, median | data/v2/timing_output.md | `{{4.699}} [4.652, 4.733]` |  |
| 454 | `4.652` | Table 9, uint64 random n = 10^5, original, lower quartile | data/v2/timing_output.md | `4.699 [{{4.652}}, 4.733]` |  |
| 455 | `4.733` | Table 9, uint64 random n = 10^5, original, upper quartile | data/v2/timing_output.md | `4.699 [4.652, {{4.733}}]` |  |
| 456 | `4.559` | Table 9, uint64 random n = 10^5, patched, median | data/v2/timing_output.md | `{{4.559}} [4.516, 4.591]` |  |
| 457 | `4.516` | Table 9, uint64 random n = 10^5, patched, lower quartile | data/v2/timing_output.md | `4.559 [{{4.516}}, 4.591]` |  |
| 458 | `4.591` | Table 9, uint64 random n = 10^5, patched, upper quartile | data/v2/timing_output.md | `4.559 [4.516, {{4.591}}]` |  |
| 459 | `0.9702` | Table 9, uint64 random n = 10^5, patched/original, ratio of medians | data/v2/timing_output.md | `{{0.9702}} [0.9686, 0.9732]` |  |
| 460 | `0.9686` | Table 9, uint64 random n = 10^5, patched/original, lower 95% bound | data/v2/timing_output.md | `0.9702 [{{0.9686}}, 0.9732]` |  |
| 461 | `0.9732` | Table 9, uint64 random n = 10^5, patched/original, upper 95% bound | data/v2/timing_output.md | `0.9702 [0.9686, {{0.9732}}]` |  |
| 462 | `0.7665` | Table 9, uint64 ascending n = 10^5, original, median | data/v2/timing_output.md | `{{0.7665}} [0.7558, 0.7727]` |  |
| 463 | `0.7558` | Table 9, uint64 ascending n = 10^5, original, lower quartile | data/v2/timing_output.md | `0.7665 [{{0.7558}}, 0.7727]` |  |
| 464 | `0.7727` | Table 9, uint64 ascending n = 10^5, original, upper quartile | data/v2/timing_output.md | `0.7665 [0.7558, {{0.7727}}]` |  |
| 465 | `0.5036` | Table 9, uint64 ascending n = 10^5, patched, median | data/v2/timing_output.md | `{{0.5036}} [0.501, 0.5054]` |  |
| 466 | `0.501` | Table 9, uint64 ascending n = 10^5, patched, lower quartile | data/v2/timing_output.md | `0.5036 [{{0.501}}, 0.5054]` |  |
| 467 | `0.5054` | Table 9, uint64 ascending n = 10^5, patched, upper quartile | data/v2/timing_output.md | `0.5036 [0.501, {{0.5054}}]` |  |
| 468 | `0.6570` | Table 9, uint64 ascending n = 10^5, patched/original, ratio of medians | data/v2/timing_output.md | `{{0.6570}} [0.6554, 0.6594]` |  |
| 469 | `0.6554` | Table 9, uint64 ascending n = 10^5, patched/original, lower 95% bound | data/v2/timing_output.md | `0.6570 [{{0.6554}}, 0.6594]` |  |
| 470 | `0.6594` | Table 9, uint64 ascending n = 10^5, patched/original, upper 95% bound | data/v2/timing_output.md | `0.6570 [0.6554, {{0.6594}}]` |  |
| 471 | `0.5296` | Table 9, uint64 descending n = 10^5, original, median | data/v2/timing_output.md | `{{0.5296}} [0.5255, 0.5322]` |  |
| 472 | `0.5255` | Table 9, uint64 descending n = 10^5, original, lower quartile | data/v2/timing_output.md | `0.5296 [{{0.5255}}, 0.5322]` |  |
| 473 | `0.5322` | Table 9, uint64 descending n = 10^5, original, upper quartile | data/v2/timing_output.md | `0.5296 [0.5255, {{0.5322}}]` |  |
| 474 | `0.5619` | Table 9, uint64 descending n = 10^5, patched, median | data/v2/timing_output.md | `{{0.5619}} [0.5595, 0.5648]` |  |
| 475 | `0.5595` | Table 9, uint64 descending n = 10^5, patched, lower quartile | data/v2/timing_output.md | `0.5619 [{{0.5595}}, 0.5648]` |  |
| 476 | `0.5648` | Table 9, uint64 descending n = 10^5, patched, upper quartile | data/v2/timing_output.md | `0.5619 [0.5595, {{0.5648}}]` |  |
| 477 | `1.0610` | Table 9, uint64 descending n = 10^5, patched/original, ratio of medians | data/v2/timing_output.md | `{{1.0610}} [1.0589, 1.0680]` |  |
| 478 | `1.0589` | Table 9, uint64 descending n = 10^5, patched/original, lower 95% bound | data/v2/timing_output.md | `1.0610 [{{1.0589}}, 1.0680]` |  |
| 479 | `1.0680` | Table 9, uint64 descending n = 10^5, patched/original, upper 95% bound | data/v2/timing_output.md | `1.0610 [1.0589, {{1.0680}}]` |  |
| 480 | `55.63` | Table 9, uint64 random n = 10^6, original, median | data/v2/timing_output.md | `{{55.63}} [55.24, 55.93]` |  |
| 481 | `55.24` | Table 9, uint64 random n = 10^6, original, lower quartile | data/v2/timing_output.md | `55.63 [{{55.24}}, 55.93]` |  |
| 482 | `55.93` | Table 9, uint64 random n = 10^6, original, upper quartile | data/v2/timing_output.md | `55.63 [55.24, {{55.93}}]` |  |
| 483 | `54.26` | Table 9, uint64 random n = 10^6, patched, median | data/v2/timing_output.md | `{{54.26}} [53.88, 54.64]` |  |
| 484 | `53.88` | Table 9, uint64 random n = 10^6, patched, lower quartile | data/v2/timing_output.md | `54.26 [{{53.88}}, 54.64]` |  |
| 485 | `54.64` | Table 9, uint64 random n = 10^6, patched, upper quartile | data/v2/timing_output.md | `54.26 [53.88, {{54.64}}]` |  |
| 486 | `0.9754` | Table 9, uint64 random n = 10^6, patched/original, ratio of medians | data/v2/timing_output.md | `{{0.9754}} [0.9738, 0.9775]` |  |
| 487 | `0.9738` | Table 9, uint64 random n = 10^6, patched/original, lower 95% bound | data/v2/timing_output.md | `0.9754 [{{0.9738}}, 0.9775]` |  |
| 488 | `0.9775` | Table 9, uint64 random n = 10^6, patched/original, upper 95% bound | data/v2/timing_output.md | `0.9754 [0.9738, {{0.9775}}]` |  |
| 489 | `8.519` | Table 9, uint64 ascending n = 10^6, original, median | data/v2/timing_output.md | `{{8.519}} [8.451, 8.667]` |  |
| 490 | `8.451` | Table 9, uint64 ascending n = 10^6, original, lower quartile | data/v2/timing_output.md | `8.519 [{{8.451}}, 8.667]` |  |
| 491 | `8.667` | Table 9, uint64 ascending n = 10^6, original, upper quartile | data/v2/timing_output.md | `8.519 [8.451, {{8.667}}]` |  |
| 492 | `5.766` | Table 9, uint64 ascending n = 10^6, patched, median | data/v2/timing_output.md | `{{5.766}} [5.74, 5.825]` |  |
| 493 | `5.74` | Table 9, uint64 ascending n = 10^6, patched, lower quartile | data/v2/timing_output.md | `5.766 [{{5.74}}, 5.825]` |  |
| 494 | `5.825` | Table 9, uint64 ascending n = 10^6, patched, upper quartile | data/v2/timing_output.md | `5.766 [5.74, {{5.825}}]` |  |
| 495 | `0.6768` | Table 9, uint64 ascending n = 10^6, patched/original, ratio of medians | data/v2/timing_output.md | `{{0.6768}} [0.6740, 0.6794]` |  |
| 496 | `0.6740` | Table 9, uint64 ascending n = 10^6, patched/original, lower 95% bound | data/v2/timing_output.md | `0.6768 [{{0.6740}}, 0.6794]` |  |
| 497 | `0.6794` | Table 9, uint64 ascending n = 10^6, patched/original, upper 95% bound | data/v2/timing_output.md | `0.6768 [0.6740, {{0.6794}}]` |  |
| 498 | `6.126` | Table 9, uint64 descending n = 10^6, original, median | data/v2/timing_output.md | `{{6.126}} [6.081, 6.184]` |  |
| 499 | `6.081` | Table 9, uint64 descending n = 10^6, original, lower quartile | data/v2/timing_output.md | `6.126 [{{6.081}}, 6.184]` |  |
| 500 | `6.184` | Table 9, uint64 descending n = 10^6, original, upper quartile | data/v2/timing_output.md | `6.126 [6.081, {{6.184}}]` |  |
| 501 | `6.248` | Table 9, uint64 descending n = 10^6, patched, median | data/v2/timing_output.md | `{{6.248}} [6.223, 6.285]` |  |
| 502 | `6.223` | Table 9, uint64 descending n = 10^6, patched, lower quartile | data/v2/timing_output.md | `6.248 [{{6.223}}, 6.285]` |  |
| 503 | `6.285` | Table 9, uint64 descending n = 10^6, patched, upper quartile | data/v2/timing_output.md | `6.248 [6.223, {{6.285}}]` |  |
| 504 | `1.0199` | Table 9, uint64 descending n = 10^6, patched/original, ratio of medians | data/v2/timing_output.md | `{{1.0199}} [1.0171, 1.0225]` |  |
| 505 | `1.0171` | Table 9, uint64 descending n = 10^6, patched/original, lower 95% bound | data/v2/timing_output.md | `1.0199 [{{1.0171}}, 1.0225]` |  |
| 506 | `1.0225` | Table 9, uint64 descending n = 10^6, patched/original, upper 95% bound | data/v2/timing_output.md | `1.0199 [1.0171, {{1.0225}}]` |  |
| 507 | `18.33` | Table 9, string random n = 10^5, original, median | data/v2/timing_output.md | `{{18.33}} [18.21, 18.47]` |  |
| 508 | `18.21` | Table 9, string random n = 10^5, original, lower quartile | data/v2/timing_output.md | `18.33 [{{18.21}}, 18.47]` |  |
| 509 | `18.47` | Table 9, string random n = 10^5, original, upper quartile | data/v2/timing_output.md | `18.33 [18.21, {{18.47}}]` |  |
| 510 | `17.45` | Table 9, string random n = 10^5, patched, median | data/v2/timing_output.md | `{{17.45}} [17.3, 17.62]` |  |
| 511 | `17.3` | Table 9, string random n = 10^5, patched, lower quartile | data/v2/timing_output.md | `17.45 [{{17.3}}, 17.62]` |  |
| 512 | `17.62` | Table 9, string random n = 10^5, patched, upper quartile | data/v2/timing_output.md | `17.45 [17.3, {{17.62}}]` |  |
| 513 | `0.9515` | Table 9, string random n = 10^5, patched/original, ratio of medians | data/v2/timing_output.md | `{{0.9515}} [0.9493, 0.9535]` |  |
| 514 | `0.9493` | Table 9, string random n = 10^5, patched/original, lower 95% bound | data/v2/timing_output.md | `0.9515 [{{0.9493}}, 0.9535]` |  |
| 515 | `0.9535` | Table 9, string random n = 10^5, patched/original, upper 95% bound | data/v2/timing_output.md | `0.9515 [0.9493, {{0.9535}}]` |  |
| 516 | `9.317` | Table 9, string ascending n = 10^5, original, median | data/v2/timing_output.md | `{{9.317}} [9.307, 9.336]` |  |
| 517 | `9.307` | Table 9, string ascending n = 10^5, original, lower quartile | data/v2/timing_output.md | `9.317 [{{9.307}}, 9.336]` |  |
| 518 | `9.336` | Table 9, string ascending n = 10^5, original, upper quartile | data/v2/timing_output.md | `9.317 [9.307, {{9.336}}]` |  |
| 519 | `5.934` | Table 9, string ascending n = 10^5, patched, median | data/v2/timing_output.md | `{{5.934}} [5.925, 5.946]` |  |
| 520 | `5.925` | Table 9, string ascending n = 10^5, patched, lower quartile | data/v2/timing_output.md | `5.934 [{{5.925}}, 5.946]` |  |
| 521 | `5.946` | Table 9, string ascending n = 10^5, patched, upper quartile | data/v2/timing_output.md | `5.934 [5.925, {{5.946}}]` |  |
| 522 | `0.6369` | Table 9, string ascending n = 10^5, patched/original, ratio of medians | data/v2/timing_output.md | `{{0.6369}} [0.6366, 0.6371]` |  |
| 523 | `0.6366` | Table 9, string ascending n = 10^5, patched/original, lower 95% bound | data/v2/timing_output.md | `0.6369 [{{0.6366}}, 0.6371]` |  |
| 524 | `0.6371` | Table 9, string ascending n = 10^5, patched/original, upper 95% bound | data/v2/timing_output.md | `0.6369 [0.6366, {{0.6371}}]` |  |
| 525 | `6.759` | Table 9, string descending n = 10^5, original, median | data/v2/timing_output.md | `{{6.759}} [6.745, 6.771]` |  |
| 526 | `6.745` | Table 9, string descending n = 10^5, original, lower quartile | data/v2/timing_output.md | `6.759 [{{6.745}}, 6.771]` |  |
| 527 | `6.771` | Table 9, string descending n = 10^5, original, upper quartile | data/v2/timing_output.md | `6.759 [6.745, {{6.771}}]` |  |
| 528 | `6.504` | Table 9, string descending n = 10^5, patched, median | data/v2/timing_output.md | `{{6.504}} [6.495, 6.516]` |  |
| 529 | `6.495` | Table 9, string descending n = 10^5, patched, lower quartile | data/v2/timing_output.md | `6.504 [{{6.495}}, 6.516]` |  |
| 530 | `6.516` | Table 9, string descending n = 10^5, patched, upper quartile | data/v2/timing_output.md | `6.504 [6.495, {{6.516}}]` |  |
| 531 | `0.9623` | Table 9, string descending n = 10^5, patched/original, ratio of medians | data/v2/timing_output.md | `{{0.9623}} [0.9618, 0.9631]` |  |
| 532 | `0.9618` | Table 9, string descending n = 10^5, patched/original, lower 95% bound | data/v2/timing_output.md | `0.9623 [{{0.9618}}, 0.9631]` |  |
| 533 | `0.9631` | Table 9, string descending n = 10^5, patched/original, upper 95% bound | data/v2/timing_output.md | `0.9623 [0.9618, {{0.9631}}]` |  |
| 534 | `353.3` | Table 9, string random n = 10^6, original, median | data/v2/timing_output.md | `{{353.3}} [350.8, 355.6]` |  |
| 535 | `350.8` | Table 9, string random n = 10^6, original, lower quartile | data/v2/timing_output.md | `353.3 [{{350.8}}, 355.6]` |  |
| 536 | `355.6` | Table 9, string random n = 10^6, original, upper quartile | data/v2/timing_output.md | `353.3 [350.8, {{355.6}}]` |  |
| 537 | `337.6` | Table 9, string random n = 10^6, patched, median | data/v2/timing_output.md | `{{337.6}} [335.9, 339.7]` |  |
| 538 | `335.9` | Table 9, string random n = 10^6, patched, lower quartile | data/v2/timing_output.md | `337.6 [{{335.9}}, 339.7]` |  |
| 539 | `339.7` | Table 9, string random n = 10^6, patched, upper quartile | data/v2/timing_output.md | `337.6 [335.9, {{339.7}}]` |  |
| 540 | `0.9555` | Table 9, string random n = 10^6, patched/original, ratio of medians | data/v2/timing_output.md | `{{0.9555}} [0.9532, 0.9576]` |  |
| 541 | `0.9532` | Table 9, string random n = 10^6, patched/original, lower 95% bound | data/v2/timing_output.md | `0.9555 [{{0.9532}}, 0.9576]` |  |
| 542 | `0.9576` | Table 9, string random n = 10^6, patched/original, upper 95% bound | data/v2/timing_output.md | `0.9555 [0.9532, {{0.9576}}]` |  |
| 543 | `108.3` | Table 9, string ascending n = 10^6, original, median | data/v2/timing_output.md | `{{108.3}} [107.5, 108.5]` |  |
| 544 | `107.5` | Table 9, string ascending n = 10^6, original, lower quartile | data/v2/timing_output.md | `108.3 [{{107.5}}, 108.5]` |  |
| 545 | `108.5` | Table 9, string ascending n = 10^6, original, upper quartile | data/v2/timing_output.md | `108.3 [107.5, {{108.5}}]` |  |
| 546 | `70.16` | Table 9, string ascending n = 10^6, patched, median | data/v2/timing_output.md | `{{70.16}} [69.83, 70.95]` |  |
| 547 | `69.83` | Table 9, string ascending n = 10^6, patched, lower quartile | data/v2/timing_output.md | `70.16 [{{69.83}}, 70.95]` |  |
| 548 | `70.95` | Table 9, string ascending n = 10^6, patched, upper quartile | data/v2/timing_output.md | `70.16 [69.83, {{70.95}}]` |  |
| 549 | `0.6481` | Table 9, string ascending n = 10^6, patched/original, ratio of medians | data/v2/timing_output.md | `{{0.6481}} [0.6471, 0.6493]` |  |
| 550 | `0.6471` | Table 9, string ascending n = 10^6, patched/original, lower 95% bound | data/v2/timing_output.md | `0.6481 [{{0.6471}}, 0.6493]` |  |
| 551 | `0.6493` | Table 9, string ascending n = 10^6, patched/original, upper 95% bound | data/v2/timing_output.md | `0.6481 [0.6471, {{0.6493}}]` |  |
| 552 | `79.46` | Table 9, string descending n = 10^6, original, median | data/v2/timing_output.md | `{{79.46}} [79.28, 79.81]` |  |
| 553 | `79.28` | Table 9, string descending n = 10^6, original, lower quartile | data/v2/timing_output.md | `79.46 [{{79.28}}, 79.81]` |  |
| 554 | `79.81` | Table 9, string descending n = 10^6, original, upper quartile | data/v2/timing_output.md | `79.46 [79.28, {{79.81}}]` |  |
| 555 | `76.8` | Table 9, string descending n = 10^6, patched, median | data/v2/timing_output.md | `{{76.8}} [76.62, 77.13]` |  |
| 556 | `76.62` | Table 9, string descending n = 10^6, patched, lower quartile | data/v2/timing_output.md | `76.8 [{{76.62}}, 77.13]` |  |
| 557 | `77.13` | Table 9, string descending n = 10^6, patched, upper quartile | data/v2/timing_output.md | `76.8 [76.62, {{77.13}}]` |  |
| 558 | `0.9666` | Table 9, string descending n = 10^6, patched/original, ratio of medians | data/v2/timing_output.md | `{{0.9666}} [0.9659, 0.9678]` |  |
| 559 | `0.9659` | Table 9, string descending n = 10^6, patched/original, lower 95% bound | data/v2/timing_output.md | `0.9666 [{{0.9659}}, 0.9678]` |  |
| 560 | `0.9678` | Table 9, string descending n = 10^6, patched/original, upper 95% bound | data/v2/timing_output.md | `0.9666 [0.9659, {{0.9678}}]` |  |
| 561 | `201` | §9.5, Table 9 caption (timed repetitions) | data/v2/summary_counts.txt | `timed repetitions per configuration: {{201}} to 201` |  |
| 562 | `95` | §9.5, Table 9 caption (bootstrap level, percent) | code/sim/timing_analyze.py | `a {{95}}% bootstrap interval` |  |
| 563 | `10{,}000` | §9.5 (bootstrap resamples) | code/sim/timing_analyze.py | `{{10,000}} resamples` |  |
| 564 | `24` | §9.5 (string length) | code/sim/timing.cpp | `length {{24}}` |  |
| 565 | `12` | §9.5 (prefix length) | code/sim/timing.cpp | `the first {{12}} characters` |  |
| 566 | `3` | §9.5 (warm-up rounds) | code/sim/timing.cpp | `{{3}} warm-up rounds` |  |
| 567 | `21` | §9.5, §10 (configurations where the patch is faster) | data/v2/summary_counts.txt | `faster {{21}}, slower` |  |
| 568 | `24` | §9.5, §10 (configurations) | data/v2/summary_counts.txt | `configurations: {{24}}` |  |
| 569 | `$2.5$--$5.2` | §9.5 (patched faster on random input, percent) | a: data/v2/timing_output.md; b: data/v2/timing_output.md; c: data/v2/timing_output.md; d: data/v2/timing_output.md; e: data/v2/timing_output.md; f: data/v2/timing_output.md; g: data/v2/timing_output.md; h: data/v2/timing_output.md | a = `{{0.9484}} [0.9455, 0.9509]`; b = `{{0.9508}} [0.9489, 0.9531]`; c = `{{0.9509}} [0.9490, 0.9532]`; d = `{{0.9630}} [0.9611, 0.9653]`; e = `{{0.9702}} [0.9686, 0.9732]`; f = `{{0.9754}} [0.9738, 0.9775]`; g = `{{0.9515}} [0.9493, 0.9535]`; h = `{{0.9555}} [0.9532, 0.9576]` | `(100*(1-max(a,b,c,d,e,f,g,h)), 100*(1-min(a,b,c,d,e,f,g,h)))` |
| 570 | `$4.3$--$6.6` | §9.5 (fewer comparisons on random input, percent) | ao: data/v2/timing_output.md; ap: data/v2/timing_output.md; bo: data/v2/timing_output.md; bp: data/v2/timing_output.md; co: data/v2/timing_output.md; cp: data/v2/timing_output.md; do: data/v2/timing_output.md; dp: data/v2/timing_output.md; eo: data/v2/timing_output.md; ep: data/v2/timing_output.md; fo: data/v2/timing_output.md; fp: data/v2/timing_output.md; go: data/v2/timing_output.md; gp: data/v2/timing_output.md; ho: data/v2/timing_output.md; hp: data/v2/timing_output.md | ao = `{{16.110}} / 15.040 /`; ap = `16.110 / {{15.040}} /`; bo = `{{20.129}} / 19.204 /`; bp = `20.129 / {{19.204}} /`; co = `{{24.097}} / 23.032 /`; cp = `24.097 / {{23.032}} /`; do = `{{15.941}} / 15.106 /`; dp = `15.941 / {{15.106}} /`; eo = `{{20.034}} / 19.115 /`; ep = `20.034 / {{19.115}} /`; fo = `{{23.984}} / 22.941 /`; fp = `23.984 / {{22.941}} /`; go = `{{20.131}} / 19.060 /`; gp = `20.131 / {{19.060}} /`; ho = `{{24.107}} / 23.032 /`; hp = `24.107 / {{23.032}} /` | `(100*min(1-ap/ao, 1-bp/bo, 1-cp/co, 1-dp/do, 1-ep/eo, 1-fp/fo, 1-gp/go, 1-hp/ho), 100*max(1-ap/ao, 1-bp/bo, 1-cp/co, 1-dp/do, 1-ep/eo, 1-fp/fo, 1-gp/go, 1-hp/ho))` |
| 571 | `$31$--$47` | §9.5 (patched faster on ascending input, percent) | a: data/v2/timing_output.md; b: data/v2/timing_output.md; c: data/v2/timing_output.md; d: data/v2/timing_output.md; e: data/v2/timing_output.md; f: data/v2/timing_output.md; g: data/v2/timing_output.md; h: data/v2/timing_output.md | a = `{{0.5582}} [0.5581, 0.5585]`; b = `{{0.5319}} [0.5308, 0.5329]`; c = `{{0.5383}} [0.5378, 0.5388]`; d = `{{0.6908}} [0.6884, 0.6917]`; e = `{{0.6570}} [0.6554, 0.6594]`; f = `{{0.6768}} [0.6740, 0.6794]`; g = `{{0.6369}} [0.6366, 0.6371]`; h = `{{0.6481}} [0.6471, 0.6493]` | `(100*(1-max(a,b,c,d,e,f,g,h)), 100*(1-min(a,b,c,d,e,f,g,h)))` |
| 572 | `33` | §9.5 (fewer comparisons on ascending input, percent, n = 10000) | o: data/v2/timing_output.md; p: data/v2/timing_output.md | o = `{{16.669}} / 11.207 /`; p = `16.669 / {{11.207}} /` | `100*(1-p/o)` |
| 573 | `33` | §10 (n = 10^5) (fewer comparisons on ascending input, percent, n = 100000) | o: data/v2/timing_output.md; p: data/v2/timing_output.md | o = `{{21.134}} / 14.164 /`; p = `21.134 / {{14.164}} /` | `100*(1-p/o)` |
| 574 | `33` | §9.5, §10 (n = 10^6) (fewer comparisons on ascending input, percent, n = 1000000) | o: data/v2/timing_output.md; p: data/v2/timing_output.md | o = `{{25.605}} / 17.131 /`; p = `25.605 / {{17.131}} /` | `100*(1-p/o)` |
| 575 | `25.605` | §10 (original, ascending, n = 1000000) | data/v2/timing_output.md | `{{25.605}} / 17.131 /` |  |
| 576 | `17.131` | §10 (patched, ascending, n = 1000000) | data/v2/timing_output.md | `25.605 / {{17.131}} /` |  |
| 577 | `$17$--$20` | §9.5 (patched faster on descending int32 input, percent) | a: data/v2/timing_output.md; b: data/v2/timing_output.md; c: data/v2/timing_output.md | a = `{{0.8335}} [0.8330, 0.8339]`; b = `{{0.8028}} [0.8009, 0.8045]`; c = `{{0.8043}} [0.8029, 0.8060]` | `(100*(1-max(a,b,c)), 100*(1-min(a,b,c)))` |
| 578 | `$3.3$--$3.8` | §9.5 (patched faster on descending strings, percent) | a: data/v2/timing_output.md; b: data/v2/timing_output.md | a = `{{0.9623}} [0.9618, 0.9631]`; b = `{{0.9666}} [0.9659, 0.9678]` | `(100*(1-max(a,b)), 100*(1-min(a,b)))` |
| 579 | `2.9` | §9.5 (patched slower, uint64 descending, n = 10000, run 1, percent) | a: data/v2/timing_output.md | a = `{{1.0291}} [1.0278, 1.0299]` | `100*(a-1)` |
| 580 | `6.1` | §9.5 (patched slower, uint64 descending, n = 100000, run 1, percent) | a: data/v2/timing_output.md | a = `{{1.0610}} [1.0589, 1.0680]` | `100*(a-1)` |
| 581 | `2.0` | §9.5 (patched slower, uint64 descending, n = 1000000, run 1, percent) | a: data/v2/timing_output.md | a = `{{1.0199}} [1.0171, 1.0225]` | `100*(a-1)` |
| 582 | `1.0` | §9.5 (patched slower, uint64 descending, n = 10000, run 2, percent) | a: data/v2/timing_output_run2.md | a = `{{1.0099}} [1.0086, 1.0107]` | `100*(a-1)` |
| 583 | `8.1` | §9.5 (patched slower, uint64 descending, n = 100000, run 2, percent) | a: data/v2/timing_output_run2.md | a = `{{1.0810}} [1.0758, 1.0836]` | `100*(a-1)` |
| 584 | `2.5` | §9.5 (patched slower, uint64 descending, n = 1000000, run 2, percent) | a: data/v2/timing_output_run2.md | a = `{{1.0252}} [1.0227, 1.0275]` | `100*(a-1)` |
| 585 | `12.002` | §9.5 (patched comparisons per key, descending, n = 10000) | data/v2/timing_output.md | `12.206 / {{12.002}} /` |  |
| 586 | `12.206` | §9.5 (original comparisons per key, descending, n = 10000) | data/v2/timing_output.md | `{{12.206}} / 12.002 /` |  |
| 587 | `1.7` | §9.5 (fewer comparisons, descending, n = 10000, percent) | o: data/v2/timing_output.md; p: data/v2/timing_output.md | o = `{{12.206}} / 12.002 /`; p = `12.206 / {{12.002}} /` | `100*(1-p/o)` |
| 588 | `15.000` | §9.5 (patched comparisons per key, descending, n = 100000); §10 | data/v2/timing_output.md | `15.164 / {{15.000}} /` |  |
| 589 | `15.164` | §9.5 (original comparisons per key, descending, n = 100000); §10 | data/v2/timing_output.md | `{{15.164}} / 15.000 /` |  |
| 590 | `1.1` | §9.5 (fewer comparisons, descending, n = 100000, percent) | o: data/v2/timing_output.md; p: data/v2/timing_output.md | o = `{{15.164}} / 15.000 /`; p = `15.164 / {{15.000}} /` | `100*(1-p/o)` |
| 591 | `18.000` | §9.5 (patched comparisons per key, descending, n = 1000000); §10 | data/v2/timing_output.md | `18.131 / {{18.000}} /` |  |
| 592 | `18.131` | §9.5 (original comparisons per key, descending, n = 1000000); §10 | data/v2/timing_output.md | `{{18.131}} / 18.000 /` |  |
| 593 | `0.7` | §9.5 (fewer comparisons, descending, n = 1000000, percent) | o: data/v2/timing_output.md; p: data/v2/timing_output.md | o = `{{18.131}} / 18.000 /`; p = `18.131 / {{18.000}} /` | `100*(1-p/o)` |
| 594 | `2` | §9.5 (installed faster than the copied original on random input, at most, percent) | a: data/v2/timing_output.md; b: data/v2/timing_output.md; c: data/v2/timing_output.md; d: data/v2/timing_output.md; e: data/v2/timing_output.md; f: data/v2/timing_output.md; g: data/v2/timing_output.md; h: data/v2/timing_output.md | a = `{{0.9838}} [0.9806, 0.9863]`; b = `{{0.9841}} [0.9824, 0.9864]`; c = `{{0.9815}} [0.9801, 0.9833]`; d = `{{0.9851}} [0.9829, 0.9875]`; e = `{{0.9952}} [0.9942, 0.9971]`; f = `{{0.9955}} [0.9937, 0.9971]`; g = `{{0.9891}} [0.9871, 0.9910]`; h = `{{0.9948}} [0.9930, 0.9962]` | `100*(1-min(a,b,c,d,e,f,g,h))` |
| 595 | `$13$--$20` | §9.5 (installed faster than the copied original on ascending int32, percent) | a: data/v2/timing_output.md; b: data/v2/timing_output.md; c: data/v2/timing_output.md | a = `{{0.8662}} [0.8657, 0.8669]`; b = `{{0.8387}} [0.8355, 0.8415]`; c = `{{0.7970}} [0.7963, 0.7978]` | `(100*(1-max(a,b,c)), 100*(1-min(a,b,c)))` |
| 596 | `6.2` | §9.5 (bimodal case, fast mode, ms) | data/v2/summary_counts.txt | `131, median {{6.2}} ms` |  |
| 597 | `12.1` | §9.5 (bimodal case, slow mode, ms) | data/v2/summary_counts.txt | `44, median {{12.1}} ms` |  |
| 598 | `12{,}571{,}558` | §10 (checks of sort_patch_test.cpp) | data/v2/reruns/sort_patch_test_check.txt | `TOTAL {{12571558}} checks` |  |
| 599 | `15.164` | §10 (original, descending, n = 10^5) | data/v2/timing_output.md | `{{15.164}} / 15.000 /` |  |
| 600 | `15.000` | §10 (patched, descending, n = 10^5) | data/v2/timing_output.md | `15.164 / {{15.000}} /` |  |
| 601 | `18.19` | Table 8, formula of Remark 7 (value from v13) | numbers/technical_note.tex | `18.19` |  |
| 602 | `25.65` | Table 8, formula of Remark 7 (value from v13) | numbers/technical_note.tex | `25.65` |  |
| 603 | `40.72` | Table 8, formula of Remark 7 (value from v13) | numbers/technical_note.tex | `40.72` |  |
| 604 | `48.30` | Table 8, formula of Remark 7 (value from v13) | numbers/technical_note.tex | `48.30` |  |
| 605 | `17.27` | Table 8, formula of Remark 7 (value from v13) | numbers/technical_note.tex | `17.27` |  |
| 606 | `24.35` | Table 8, formula of Remark 7 (value from v13) | numbers/technical_note.tex | `24.35` |  |
| 607 | `31.47` | Table 8, formula of Remark 7 (value from v13) | numbers/technical_note.tex | `31.47` |  |
| 608 | `38.64` | Table 8, formula of Remark 7 (value from v13) | numbers/technical_note.tex | `38.64` |  |
| 609 | `45.83` | Table 8, formula of Remark 7 (value from v13) | numbers/technical_note.tex | `45.83` |  |
| 610 | `33.17` | Table 8, three-type formula at 10^6; also App. G libstdc++ depth at 10^6 (row from depth_summary.txt above) | numbers/technical_note.tex | `33.17` |  |
| 611 | `20{,}000` | Table 8 caption (runs for n <= 10^5) | numbers/technical_note.tex | `20{,}000` |  |
| 612 | `3{,}000` | Table 8 caption (runs at 10^6) | numbers/technical_note.tex | `3{,}000` |  |
| 613 | `120` | Table 8 caption (runs at 10^8) | numbers/technical_note.tex | `120` |  |
| 614 | `0.82` | abstract-level rate, §1, §1.1, §7 after Cor. 4, Table 3 (real std::sort at 10^6, percent) | k: data/v2/replication/depth_results_v2.csv; N: data/v2/replication/depth_results_v2.csv | k = `1000000,38,real,48960,{{402}}`; N = `1000000,38,real,{{48960}},402` | `100*k/N` |
| 615 | `0.8` | abstract (real std::sort at 10^6, percent) | k: data/v2/replication/depth_results_v2.csv; N: data/v2/replication/depth_results_v2.csv | k = `1000000,38,real,48960,{{402}}`; N = `1000000,38,real,{{48960}},402` | `100*k/N` |
| 616 | `0.0103(8)` | Table 5 rate (percent, se), n = 10000, real; Remark 7 for the model at 10^6 | k: data/v2/depth_results_v2.csv; N: data/v2/depth_results_v2.csv | k = `10000,26,real,1548384,{{160}}`; N = `10000,26,real,{{1548384}},160` | `(100*k/N, 100*sqrt(k/N*(1-k/N)/N))` |
| 617 | `0.0094(2)` | Table 5 rate (percent, se), n = 10000, model1; Remark 7 for the model at 10^6 | k: data/v2/depth_results_v2.csv; N: data/v2/depth_results_v2.csv | k = `10000,26,model1,15483840,{{1459}}`; N = `10000,26,model1,{{15483840}},1459` | `(100*k/N, 100*sqrt(k/N*(1-k/N)/N))` |
| 618 | `0.821(41)` | Table 5 rate (percent, se), n = 1000000, real; Remark 7 for the model at 10^6 | k: data/v2/replication/depth_results_v2.csv; N: data/v2/replication/depth_results_v2.csv | k = `1000000,38,real,48960,{{402}}`; N = `1000000,38,real,{{48960}},402` | `(100*k/N, 100*sqrt(k/N*(1-k/N)/N))` |
| 619 | `0.871(13)` | Table 5 rate (percent, se), n = 1000000, model1; Remark 7 for the model at 10^6 | k: data/v2/replication/depth_results_v2.csv; N: data/v2/replication/depth_results_v2.csv | k = `1000000,38,model1,489600,{{4264}}`; N = `1000000,38,model1,{{489600}},4264` | `(100*k/N, 100*sqrt(k/N*(1-k/N)/N))` |
| 620 | `1.005(49)` | Table 5 rate (percent, se), n = 1048575, real; Remark 7 for the model at 10^6 | k: data/v2/replication/depth_results_v2.csv; N: data/v2/replication/depth_results_v2.csv | k = `1048575,38,real,41580,{{418}}`; N = `1048575,38,real,{{41580}},418` | `(100*k/N, 100*sqrt(k/N*(1-k/N)/N))` |
| 621 | `1.026(8)` | Table 5 rate (percent, se), n = 1048575, model1; Remark 7 for the model at 10^6 | k: data/v2/diag/depth_results_v2.csv; N: data/v2/diag/depth_results_v2.csv | k = `1048575,38,model1,1663200,{{17060}}`; N = `1048575,38,model1,{{1663200}},17060` | `(100*k/N, 100*sqrt(k/N*(1-k/N)/N))` |
| 622 | `0.054(6)` | §9.3 (textbook model at 10^6, percent, se) | k: data/v2/depth_results_v2.csv; N: data/v2/depth_results_v2.csv | k = `model0,146880,{{79}}`; N = `model0,{{146880}},79` | `(100*k/N, 100*sqrt(k/N*(1-k/N)/N))` |
| 623 | `2.41` | §2.2 and footnote (log_{4/3} n = 2.41 log2 n) | data/v2/r1/r1_analysis.md | `1/log2(4/3) = {{2.4094}}` |  |
| 624 | `0.481146` | Remark 8 (minimum of the exponent, std::sort) | data/v2/r1/depth_limit_exponent_output.txt | `min_(theta>1) alpha = {{0.481146459}}` |  |
| 625 | `20.11(6)` | App. G depth table, libc++ int, n = 100000 (mean, se) | a: data/checks_libs/depth_summary.txt; sa: data/v2/r1/r1_analysis.md | a = `mean= {{20.11}} min`; sa = `libc++ std::sort<int> (bitset partition) n=100000 runs=200 mean=20.110 se={{0.0633}}` | `(a, sa)` |
| 626 | `25.99(9)` | App. G depth table, libc++ int, n = 1000000 (mean, se) | a: data/checks_libs/depth_summary.txt; sa: data/v2/r1/r1_analysis.md | a = `mean= {{25.99}} min`; sa = `libc++ std::sort<int> (bitset partition) n=1000000 runs=100 mean=25.990 se={{0.0916}}` | `(a, sa)` |
| 627 | `31.80(26)` | App. G depth table, libc++ int, n = 10000000 (mean, se) | a: data/checks_libs/depth_summary.txt; sa: data/v2/r1/r1_analysis.md | a = `mean= {{31.80}} min`; sa = `libc++ std::sort<int> (bitset partition) n=10000000 runs=20 mean=31.800 se={{0.2575}}` | `(a, sa)` |
| 628 | `5.88(11)` | App. G depth table, libc++ int, increment 100000->1000000 (difference of the printed means, se) | a: data/checks_libs/depth_summary.txt; b: data/checks_libs/depth_summary.txt; sb: data/v2/r1/r1_analysis.md | a = `mean= {{20.11}} min`; b = `mean= {{25.99}} min`; sb = `libc++ std::sort<int> (bitset partition) increment 100000->1000000: se={{0.1113}}` | `(b - a, sb)` |
| 629 | `5.81(27)` | App. G depth table, libc++ int, increment 1000000->10000000 (difference of the printed means, se) | a: data/checks_libs/depth_summary.txt; b: data/checks_libs/depth_summary.txt; sb: data/v2/r1/r1_analysis.md | a = `mean= {{25.99}} min`; b = `mean= {{31.80}} min`; sb = `libc++ std::sort<int> (bitset partition) increment 1000000->10000000: se={{0.2733}}` | `(b - a, sb)` |
| 630 | `19.98(6)` | App. G depth table, libc++ user cmp, n = 100000 (mean, se) | a: data/checks_libs/depth_summary.txt; sa: data/v2/r1/r1_analysis.md | a = `mean= {{19.98}} min`; sa = `libc++ std::sort, user comparator n=100000 runs=200 mean=19.975 se={{0.0573}}` | `(a, sa)` |
| 631 | `26.04(9)` | App. G depth table, libc++ user cmp, n = 1000000 (mean, se) | a: data/checks_libs/depth_summary.txt; sa: data/v2/r1/r1_analysis.md | a = `mean= {{26.04}} min`; sa = `libc++ std::sort, user comparator n=1000000 runs=100 mean=26.040 se={{0.0909}}` | `(a, sa)` |
| 632 | `31.75(28)` | App. G depth table, libc++ user cmp, n = 10000000 (mean, se) | a: data/checks_libs/depth_summary.txt; sa: data/v2/r1/r1_analysis.md | a = `mean= {{31.75}} min`; sa = `libc++ std::sort, user comparator n=10000000 runs=20 mean=31.750 se={{0.2798}}` | `(a, sa)` |
| 633 | `6.06(11)` | App. G depth table, libc++ user cmp, increment 100000->1000000 (difference of the printed means, se) | a: data/checks_libs/depth_summary.txt; b: data/checks_libs/depth_summary.txt; sb: data/v2/r1/r1_analysis.md | a = `mean= {{19.98}} min`; b = `mean= {{26.04}} min`; sb = `libc++ std::sort, user comparator increment 100000->1000000: se={{0.1075}}` | `(b - a, sb)` |
| 634 | `5.71(29)` | App. G depth table, libc++ user cmp, increment 1000000->10000000 (difference of the printed means, se) | a: data/checks_libs/depth_summary.txt; b: data/checks_libs/depth_summary.txt; sb: data/v2/r1/r1_analysis.md | a = `mean= {{26.04}} min`; b = `mean= {{31.75}} min`; sb = `libc++ std::sort, user comparator increment 1000000->10000000: se={{0.2942}}` | `(b - a, sb)` |
| 635 | `18.27(6)` | App. G depth table, MSVC, n = 100000 (mean, se) | a: data/checks_libs/depth_summary.txt; sa: data/v2/r1/r1_analysis.md | a = `mean= {{18.27}} min`; sa = `MSVC STL std::sort n=100000 runs=200 mean=18.270 se={{0.0617}}` | `(a, sa)` |
| 636 | `24.00(8)` | App. G depth table, MSVC, n = 1000000 (mean, se) | a: data/checks_libs/depth_summary.txt; sa: data/v2/r1/r1_analysis.md | a = `mean= {{24.00}} min`; sa = `MSVC STL std::sort n=1000000 runs=100 mean=24.000 se={{0.0841}}` | `(a, sa)` |
| 637 | `29.85(21)` | App. G depth table, MSVC, n = 10000000 (mean, se) | a: data/checks_libs/depth_summary.txt; sa: data/v2/r1/r1_analysis.md | a = `mean= {{29.85}} min`; sa = `MSVC STL std::sort n=10000000 runs=20 mean=29.850 se={{0.2087}}` | `(a, sa)` |
| 638 | `5.73(10)` | App. G depth table, MSVC, increment 100000->1000000 (difference of the printed means, se) | a: data/checks_libs/depth_summary.txt; b: data/checks_libs/depth_summary.txt; sb: data/v2/r1/r1_analysis.md | a = `mean= {{18.27}} min`; b = `mean= {{24.00}} min`; sb = `MSVC STL std::sort increment 100000->1000000: se={{0.1043}}` | `(b - a, sb)` |
| 639 | `5.85(23)` | App. G depth table, MSVC, increment 1000000->10000000 (difference of the printed means, se) | a: data/checks_libs/depth_summary.txt; b: data/checks_libs/depth_summary.txt; sb: data/v2/r1/r1_analysis.md | a = `mean= {{24.00}} min`; b = `mean= {{29.85}} min`; sb = `MSVC STL std::sort increment 1000000->10000000: se={{0.2250}}` | `(b - a, sb)` |
| 640 | `25.84(11)` | App. G depth table, libstdc++, n = 100000 (mean, se) | a: data/checks_libs/depth_summary.txt; sa: data/v2/r1/r1_analysis.md | a = `mean= {{25.84}} min`; sa = `libstdc++ 13 std::sort n=100000 runs=200 mean=25.845 se={{0.1075}}` | `(a, sa)` |
| 641 | `33.17(14)` | App. G depth table, libstdc++, n = 1000000 (mean, se) | a: data/checks_libs/depth_summary.txt; sa: data/v2/r1/r1_analysis.md | a = `mean= {{33.17}} min`; sa = `libstdc++ 13 std::sort n=1000000 runs=100 mean=33.170 se={{0.1400}}` | `(a, sa)` |
| 642 | `40.35(33)` | App. G depth table, libstdc++, n = 10000000 (mean, se) | a: data/checks_libs/depth_summary.txt; sa: data/v2/r1/r1_analysis.md | a = `mean= {{40.35}} min`; sa = `libstdc++ 13 std::sort n=10000000 runs=20 mean=40.350 se={{0.3346}}` | `(a, sa)` |
| 643 | `7.33(18)` | App. G depth table, libstdc++, increment 100000->1000000 (difference of the printed means, se) | a: data/checks_libs/depth_summary.txt; b: data/checks_libs/depth_summary.txt; sb: data/v2/r1/r1_analysis.md | a = `mean= {{25.84}} min`; b = `mean= {{33.17}} min`; sb = `libstdc++ 13 std::sort increment 100000->1000000: se={{0.1765}}` | `(b - a, sb)` |
| 644 | `7.18(36)` | App. G depth table, libstdc++, increment 1000000->10000000 (difference of the printed means, se) | a: data/checks_libs/depth_summary.txt; b: data/checks_libs/depth_summary.txt; sb: data/v2/r1/r1_analysis.md | a = `mean= {{33.17}} min`; b = `mean= {{40.35}} min`; sb = `libstdc++ 13 std::sort increment 1000000->10000000: se={{0.3627}}` | `(b - a, sb)` |
| 645 | `12{,}327` | App. G (inputs of the libc++ comparison check) | data/checks_libs/cmp_check_output.txt | `cases={{12327}}` |  |
| 646 | `5.2` | §9.5 compact table, int32 10000, random time reduction (percent) | data/v2/r1/r1_analysis.md | `{{5.2}} [4.9, 5.4]` |  |
| 647 | `4.9` | §9.5 compact table, int32 10000, random time lower (percent) | data/v2/r1/r1_analysis.md | `5.2 [{{4.9}}, 5.4]` |  |
| 648 | `5.4` | §9.5 compact table, int32 10000, random time upper (percent) | data/v2/r1/r1_analysis.md | `5.2 [4.9, {{5.4}}]` |  |
| 649 | `44.2` | §9.5 compact table, int32 10000, ascending time reduction (percent) | data/v2/r1/r1_analysis.md | `{{44.2}} [44.1, 44.2]` |  |
| 650 | `44.1` | §9.5 compact table, int32 10000, ascending time lower (percent) | data/v2/r1/r1_analysis.md | `44.2 [{{44.1}}, 44.2]` |  |
| 651 | `44.2` | §9.5 compact table, int32 10000, ascending time upper (percent) | data/v2/r1/r1_analysis.md | `44.2 [44.1, {{44.2}}]` |  |
| 652 | `16.6` | §9.5 compact table, int32 10000, descending time reduction (percent) | data/v2/r1/r1_analysis.md | `{{16.6}} [16.6, 16.7]` |  |
| 653 | `16.6` | §9.5 compact table, int32 10000, descending time lower (percent) | data/v2/r1/r1_analysis.md | `16.6 [{{16.6}}, 16.7]` |  |
| 654 | `16.7` | §9.5 compact table, int32 10000, descending time upper (percent) | data/v2/r1/r1_analysis.md | `16.6 [16.6, {{16.7}}]` |  |
| 655 | `6.6` | §9.5 compact table, int32 10000, random comparisons reduction (percent) | data/v2/r1/r1_analysis.md | `{{6.6}} (16.110 -> 15.040)` |  |
| 656 | `4.9` | §9.5 compact table, int32 100000, random time reduction (percent) | data/v2/r1/r1_analysis.md | `{{4.9}} [4.7, 5.1]` |  |
| 657 | `4.7` | §9.5 compact table, int32 100000, random time lower (percent) | data/v2/r1/r1_analysis.md | `4.9 [{{4.7}}, 5.1]` |  |
| 658 | `5.1` | §9.5 compact table, int32 100000, random time upper (percent) | data/v2/r1/r1_analysis.md | `4.9 [4.7, {{5.1}}]` |  |
| 659 | `46.8` | §9.5 compact table, int32 100000, ascending time reduction (percent) | data/v2/r1/r1_analysis.md | `{{46.8}} [46.7, 46.9]` |  |
| 660 | `46.7` | §9.5 compact table, int32 100000, ascending time lower (percent) | data/v2/r1/r1_analysis.md | `46.8 [{{46.7}}, 46.9]` |  |
| 661 | `46.9` | §9.5 compact table, int32 100000, ascending time upper (percent) | data/v2/r1/r1_analysis.md | `46.8 [46.7, {{46.9}}]` |  |
| 662 | `19.7` | §9.5 compact table, int32 100000, descending time reduction (percent) | data/v2/r1/r1_analysis.md | `{{19.7}} [19.6, 19.9]` |  |
| 663 | `19.6` | §9.5 compact table, int32 100000, descending time lower (percent) | data/v2/r1/r1_analysis.md | `19.7 [{{19.6}}, 19.9]` |  |
| 664 | `19.9` | §9.5 compact table, int32 100000, descending time upper (percent) | data/v2/r1/r1_analysis.md | `19.7 [19.6, {{19.9}}]` |  |
| 665 | `4.6` | §9.5 compact table, int32 100000, random comparisons reduction (percent) | data/v2/r1/r1_analysis.md | `{{4.6}} (20.129 -> 19.204)` |  |
| 666 | `4.9` | §9.5 compact table, int32 1000000, random time reduction (percent) | data/v2/r1/r1_analysis.md | `{{4.9}} [4.7, 5.1]` |  |
| 667 | `4.7` | §9.5 compact table, int32 1000000, random time lower (percent) | data/v2/r1/r1_analysis.md | `4.9 [{{4.7}}, 5.1]` |  |
| 668 | `5.1` | §9.5 compact table, int32 1000000, random time upper (percent) | data/v2/r1/r1_analysis.md | `4.9 [4.7, {{5.1}}]` |  |
| 669 | `46.2` | §9.5 compact table, int32 1000000, ascending time reduction (percent) | data/v2/r1/r1_analysis.md | `{{46.2}} [46.1, 46.2]` |  |
| 670 | `46.1` | §9.5 compact table, int32 1000000, ascending time lower (percent) | data/v2/r1/r1_analysis.md | `46.2 [{{46.1}}, 46.2]` |  |
| 671 | `46.2` | §9.5 compact table, int32 1000000, ascending time upper (percent) | data/v2/r1/r1_analysis.md | `46.2 [46.1, {{46.2}}]` |  |
| 672 | `19.6` | §9.5 compact table, int32 1000000, descending time reduction (percent) | data/v2/r1/r1_analysis.md | `{{19.6}} [19.4, 19.7]` |  |
| 673 | `19.4` | §9.5 compact table, int32 1000000, descending time lower (percent) | data/v2/r1/r1_analysis.md | `19.6 [{{19.4}}, 19.7]` |  |
| 674 | `19.7` | §9.5 compact table, int32 1000000, descending time upper (percent) | data/v2/r1/r1_analysis.md | `19.6 [19.4, {{19.7}}]` |  |
| 675 | `4.4` | §9.5 compact table, int32 1000000, random comparisons reduction (percent) | data/v2/r1/r1_analysis.md | `{{4.4}} (24.097 -> 23.032)` |  |
| 676 | `3.7` | §9.5 compact table, uint64 10000, random time reduction (percent) | data/v2/r1/r1_analysis.md | `{{3.7}} [3.5, 3.9]` |  |
| 677 | `3.5` | §9.5 compact table, uint64 10000, random time lower (percent) | data/v2/r1/r1_analysis.md | `3.7 [{{3.5}}, 3.9]` |  |
| 678 | `3.9` | §9.5 compact table, uint64 10000, random time upper (percent) | data/v2/r1/r1_analysis.md | `3.7 [3.5, {{3.9}}]` |  |
| 679 | `30.9` | §9.5 compact table, uint64 10000, ascending time reduction (percent) | data/v2/r1/r1_analysis.md | `{{30.9}} [30.8, 31.2]` |  |
| 680 | `30.8` | §9.5 compact table, uint64 10000, ascending time lower (percent) | data/v2/r1/r1_analysis.md | `30.9 [{{30.8}}, 31.2]` |  |
| 681 | `31.2` | §9.5 compact table, uint64 10000, ascending time upper (percent) | data/v2/r1/r1_analysis.md | `30.9 [30.8, {{31.2}}]` |  |
| 682 | `-2.9` | §9.5 compact table, uint64 10000, descending time reduction (percent) | data/v2/r1/r1_analysis.md | `{{-2.9}} [-3.0, -2.8]` |  |
| 683 | `-3.0` | §9.5 compact table, uint64 10000, descending time lower (percent) | data/v2/r1/r1_analysis.md | `-2.9 [{{-3.0}}, -2.8]` |  |
| 684 | `-2.8` | §9.5 compact table, uint64 10000, descending time upper (percent) | data/v2/r1/r1_analysis.md | `-2.9 [-3.0, {{-2.8}}]` |  |
| 685 | `5.2` | §9.5 compact table, uint64 10000, random comparisons reduction (percent) | data/v2/r1/r1_analysis.md | `{{5.2}} (15.941 -> 15.106)` |  |
| 686 | `3.0` | §9.5 compact table, uint64 100000, random time reduction (percent) | data/v2/r1/r1_analysis.md | `{{3.0}} [2.7, 3.1]` |  |
| 687 | `2.7` | §9.5 compact table, uint64 100000, random time lower (percent) | data/v2/r1/r1_analysis.md | `3.0 [{{2.7}}, 3.1]` |  |
| 688 | `3.1` | §9.5 compact table, uint64 100000, random time upper (percent) | data/v2/r1/r1_analysis.md | `3.0 [2.7, {{3.1}}]` |  |
| 689 | `34.3` | §9.5 compact table, uint64 100000, ascending time reduction (percent) | data/v2/r1/r1_analysis.md | `{{34.3}} [34.1, 34.5]` |  |
| 690 | `34.1` | §9.5 compact table, uint64 100000, ascending time lower (percent) | data/v2/r1/r1_analysis.md | `34.3 [{{34.1}}, 34.5]` |  |
| 691 | `34.5` | §9.5 compact table, uint64 100000, ascending time upper (percent) | data/v2/r1/r1_analysis.md | `34.3 [34.1, {{34.5}}]` |  |
| 692 | `-6.1` | §9.5 compact table, uint64 100000, descending time reduction (percent) | data/v2/r1/r1_analysis.md | `{{-6.1}} [-6.8, -5.9]` |  |
| 693 | `-6.8` | §9.5 compact table, uint64 100000, descending time lower (percent) | data/v2/r1/r1_analysis.md | `-6.1 [{{-6.8}}, -5.9]` |  |
| 694 | `-5.9` | §9.5 compact table, uint64 100000, descending time upper (percent) | data/v2/r1/r1_analysis.md | `-6.1 [-6.8, {{-5.9}}]` |  |
| 695 | `4.6` | §9.5 compact table, uint64 100000, random comparisons reduction (percent) | data/v2/r1/r1_analysis.md | `{{4.6}} (20.034 -> 19.115)` |  |
| 696 | `2.5` | §9.5 compact table, uint64 1000000, random time reduction (percent) | data/v2/r1/r1_analysis.md | `{{2.5}} [2.2, 2.6]` |  |
| 697 | `2.2` | §9.5 compact table, uint64 1000000, random time lower (percent) | data/v2/r1/r1_analysis.md | `2.5 [{{2.2}}, 2.6]` |  |
| 698 | `2.6` | §9.5 compact table, uint64 1000000, random time upper (percent) | data/v2/r1/r1_analysis.md | `2.5 [2.2, {{2.6}}]` |  |
| 699 | `32.3` | §9.5 compact table, uint64 1000000, ascending time reduction (percent) | data/v2/r1/r1_analysis.md | `{{32.3}} [32.1, 32.6]` |  |
| 700 | `32.1` | §9.5 compact table, uint64 1000000, ascending time lower (percent) | data/v2/r1/r1_analysis.md | `32.3 [{{32.1}}, 32.6]` |  |
| 701 | `32.6` | §9.5 compact table, uint64 1000000, ascending time upper (percent) | data/v2/r1/r1_analysis.md | `32.3 [32.1, {{32.6}}]` |  |
| 702 | `-2.0` | §9.5 compact table, uint64 1000000, descending time reduction (percent) | data/v2/r1/r1_analysis.md | `{{-2.0}} [-2.2, -1.7]` |  |
| 703 | `-2.2` | §9.5 compact table, uint64 1000000, descending time lower (percent) | data/v2/r1/r1_analysis.md | `-2.0 [{{-2.2}}, -1.7]` |  |
| 704 | `-1.7` | §9.5 compact table, uint64 1000000, descending time upper (percent) | data/v2/r1/r1_analysis.md | `-2.0 [-2.2, {{-1.7}}]` |  |
| 705 | `4.3` | §9.5 compact table, uint64 1000000, random comparisons reduction (percent) | data/v2/r1/r1_analysis.md | `{{4.3}} (23.984 -> 22.941)` |  |
| 706 | `4.8` | §9.5 compact table, string 100000, random time reduction (percent) | data/v2/r1/r1_analysis.md | `{{4.8}} [4.6, 5.1]` |  |
| 707 | `4.6` | §9.5 compact table, string 100000, random time lower (percent) | data/v2/r1/r1_analysis.md | `4.8 [{{4.6}}, 5.1]` |  |
| 708 | `5.1` | §9.5 compact table, string 100000, random time upper (percent) | data/v2/r1/r1_analysis.md | `4.8 [4.6, {{5.1}}]` |  |
| 709 | `36.3` | §9.5 compact table, string 100000, ascending time reduction (percent) | data/v2/r1/r1_analysis.md | `{{36.3}} [36.3, 36.3]` |  |
| 710 | `36.3` | §9.5 compact table, string 100000, ascending time lower (percent) | data/v2/r1/r1_analysis.md | `36.3 [{{36.3}}, 36.3]` |  |
| 711 | `36.3` | §9.5 compact table, string 100000, ascending time upper (percent) | data/v2/r1/r1_analysis.md | `36.3 [36.3, {{36.3}}]` |  |
| 712 | `3.8` | §9.5 compact table, string 100000, descending time reduction (percent) | data/v2/r1/r1_analysis.md | `{{3.8}} [3.7, 3.8]` |  |
| 713 | `3.7` | §9.5 compact table, string 100000, descending time lower (percent) | data/v2/r1/r1_analysis.md | `3.8 [{{3.7}}, 3.8]` |  |
| 714 | `3.8` | §9.5 compact table, string 100000, descending time upper (percent) | data/v2/r1/r1_analysis.md | `3.8 [3.7, {{3.8}}]` |  |
| 715 | `5.3` | §9.5 compact table, string 100000, random comparisons reduction (percent) | data/v2/r1/r1_analysis.md | `{{5.3}} (20.131 -> 19.060)` |  |
| 716 | `4.4` | §9.5 compact table, string 1000000, random time reduction (percent) | data/v2/r1/r1_analysis.md | `{{4.4}} [4.2, 4.7]` |  |
| 717 | `4.2` | §9.5 compact table, string 1000000, random time lower (percent) | data/v2/r1/r1_analysis.md | `4.4 [{{4.2}}, 4.7]` |  |
| 718 | `4.7` | §9.5 compact table, string 1000000, random time upper (percent) | data/v2/r1/r1_analysis.md | `4.4 [4.2, {{4.7}}]` |  |
| 719 | `35.2` | §9.5 compact table, string 1000000, ascending time reduction (percent) | data/v2/r1/r1_analysis.md | `{{35.2}} [35.1, 35.3]` |  |
| 720 | `35.1` | §9.5 compact table, string 1000000, ascending time lower (percent) | data/v2/r1/r1_analysis.md | `35.2 [{{35.1}}, 35.3]` |  |
| 721 | `35.3` | §9.5 compact table, string 1000000, ascending time upper (percent) | data/v2/r1/r1_analysis.md | `35.2 [35.1, {{35.3}}]` |  |
| 722 | `3.3` | §9.5 compact table, string 1000000, descending time reduction (percent) | data/v2/r1/r1_analysis.md | `{{3.3}} [3.2, 3.4]` |  |
| 723 | `3.2` | §9.5 compact table, string 1000000, descending time lower (percent) | data/v2/r1/r1_analysis.md | `3.3 [{{3.2}}, 3.4]` |  |
| 724 | `3.4` | §9.5 compact table, string 1000000, descending time upper (percent) | data/v2/r1/r1_analysis.md | `3.3 [3.2, {{3.4}}]` |  |
| 725 | `4.5` | §9.5 compact table, string 1000000, random comparisons reduction (percent) | data/v2/r1/r1_analysis.md | `{{4.5}} (24.107 -> 23.032)` |  |
| 726 | `0.3708` | Table 9, int32 random n = 10000, installed, median | data/v2/timing_output.md | `{{0.3708}} [0.3672, 0.3752]` |  |
| 727 | `0.3672` | Table 9, int32 random n = 10000, installed, lower quartile | data/v2/timing_output.md | `0.3708 [{{0.3672}}, 0.3752]` |  |
| 728 | `0.3752` | Table 9, int32 random n = 10000, installed, upper quartile | data/v2/timing_output.md | `0.3708 [0.3672, {{0.3752}}]` |  |
| 729 | `0.06402` | Table 9, int32 ascending n = 10000, installed, median | data/v2/timing_output.md | `{{0.06402}} [0.06386, 0.06432]` |  |
| 730 | `0.06386` | Table 9, int32 ascending n = 10000, installed, lower quartile | data/v2/timing_output.md | `0.06402 [{{0.06386}}, 0.06432]` |  |
| 731 | `0.06432` | Table 9, int32 ascending n = 10000, installed, upper quartile | data/v2/timing_output.md | `0.06402 [0.06386, {{0.06432}}]` |  |
| 732 | `0.04828` | Table 9, int32 descending n = 10000, installed, median | data/v2/timing_output.md | `{{0.04828}} [0.04818, 0.04839]` |  |
| 733 | `0.04818` | Table 9, int32 descending n = 10000, installed, lower quartile | data/v2/timing_output.md | `0.04828 [{{0.04818}}, 0.04839]` |  |
| 734 | `0.04839` | Table 9, int32 descending n = 10000, installed, upper quartile | data/v2/timing_output.md | `0.04828 [0.04818, {{0.04839}}]` |  |
| 735 | `4.615` | Table 9, int32 random n = 100000, installed, median | data/v2/timing_output.md | `{{4.615}} [4.587, 4.655]` |  |
| 736 | `4.587` | Table 9, int32 random n = 100000, installed, lower quartile | data/v2/timing_output.md | `4.615 [{{4.587}}, 4.655]` |  |
| 737 | `4.655` | Table 9, int32 random n = 100000, installed, upper quartile | data/v2/timing_output.md | `4.615 [4.587, {{4.655}}]` |  |
| 738 | `0.7374` | Table 9, int32 ascending n = 100000, installed, median | data/v2/timing_output.md | `{{0.7374}} [0.7307, 0.749]` |  |
| 739 | `0.7307` | Table 9, int32 ascending n = 100000, installed, lower quartile | data/v2/timing_output.md | `0.7374 [{{0.7307}}, 0.749]` |  |
| 740 | `0.749` | Table 9, int32 ascending n = 100000, installed, upper quartile | data/v2/timing_output.md | `0.7374 [0.7307, {{0.749}}]` |  |
| 741 | `0.5385` | Table 9, int32 descending n = 100000, installed, median | data/v2/timing_output.md | `{{0.5385}} [0.5354, 0.5397]` |  |
| 742 | `0.5354` | Table 9, int32 descending n = 100000, installed, lower quartile | data/v2/timing_output.md | `0.5385 [{{0.5354}}, 0.5397]` |  |
| 743 | `0.5397` | Table 9, int32 descending n = 100000, installed, upper quartile | data/v2/timing_output.md | `0.5385 [0.5354, {{0.5397}}]` |  |
| 744 | `54.87` | Table 9, int32 random n = 1000000, installed, median | data/v2/timing_output.md | `{{54.87}} [54.44, 55.21]` |  |
| 745 | `54.44` | Table 9, int32 random n = 1000000, installed, lower quartile | data/v2/timing_output.md | `54.87 [{{54.44}}, 55.21]` |  |
| 746 | `55.21` | Table 9, int32 random n = 1000000, installed, upper quartile | data/v2/timing_output.md | `54.87 [54.44, {{55.21}}]` |  |
| 747 | `8.138` | Table 9, int32 ascending n = 1000000, installed, median | data/v2/timing_output.md | `{{8.138}} [8.119, 8.161]` |  |
| 748 | `8.119` | Table 9, int32 ascending n = 1000000, installed, lower quartile | data/v2/timing_output.md | `8.138 [{{8.119}}, 8.161]` |  |
| 749 | `8.161` | Table 9, int32 ascending n = 1000000, installed, upper quartile | data/v2/timing_output.md | `8.138 [8.119, {{8.161}}]` |  |
| 750 | `6.033` | Table 9, int32 descending n = 1000000, installed, median | data/v2/timing_output.md | `{{6.033}} [6.008, 6.054]` |  |
| 751 | `6.008` | Table 9, int32 descending n = 1000000, installed, lower quartile | data/v2/timing_output.md | `6.033 [{{6.008}}, 6.054]` |  |
| 752 | `6.054` | Table 9, int32 descending n = 1000000, installed, upper quartile | data/v2/timing_output.md | `6.033 [6.008, {{6.054}}]` |  |
| 753 | `0.3757` | Table 9, uint64 random n = 10000, installed, median | data/v2/timing_output.md | `{{0.3757}} [0.3722, 0.3782]` |  |
| 754 | `0.3722` | Table 9, uint64 random n = 10000, installed, lower quartile | data/v2/timing_output.md | `0.3757 [{{0.3722}}, 0.3782]` |  |
| 755 | `0.3782` | Table 9, uint64 random n = 10000, installed, upper quartile | data/v2/timing_output.md | `0.3757 [0.3722, {{0.3782}}]` |  |
| 756 | `0.06488` | Table 9, uint64 ascending n = 10000, installed, median | data/v2/timing_output.md | `{{0.06488}} [0.06471, 0.06555]` |  |
| 757 | `0.06471` | Table 9, uint64 ascending n = 10000, installed, lower quartile | data/v2/timing_output.md | `0.06488 [{{0.06471}}, 0.06555]` |  |
| 758 | `0.06555` | Table 9, uint64 ascending n = 10000, installed, upper quartile | data/v2/timing_output.md | `0.06488 [0.06471, {{0.06555}}]` |  |
| 759 | `0.04813` | Table 9, uint64 descending n = 10000, installed, median | data/v2/timing_output.md | `{{0.04813}} [0.04789, 0.04828]` |  |
| 760 | `0.04789` | Table 9, uint64 descending n = 10000, installed, lower quartile | data/v2/timing_output.md | `0.04813 [{{0.04789}}, 0.04828]` |  |
| 761 | `0.04828` | Table 9, uint64 descending n = 10000, installed, upper quartile | data/v2/timing_output.md | `0.04813 [0.04789, {{0.04828}}]` |  |
| 762 | `4.676` | Table 9, uint64 random n = 100000, installed, median | data/v2/timing_output.md | `{{4.676}} [4.629, 4.709]` |  |
| 763 | `4.629` | Table 9, uint64 random n = 100000, installed, lower quartile | data/v2/timing_output.md | `4.676 [{{4.629}}, 4.709]` |  |
| 764 | `4.709` | Table 9, uint64 random n = 100000, installed, upper quartile | data/v2/timing_output.md | `4.676 [4.629, {{4.709}}]` |  |
| 765 | `0.7661` | Table 9, uint64 ascending n = 100000, installed, median | data/v2/timing_output.md | `{{0.7661}} [0.745, 0.7756]` |  |
| 766 | `0.745` | Table 9, uint64 ascending n = 100000, installed, lower quartile | data/v2/timing_output.md | `0.7661 [{{0.745}}, 0.7756]` |  |
| 767 | `0.7756` | Table 9, uint64 ascending n = 100000, installed, upper quartile | data/v2/timing_output.md | `0.7661 [0.745, {{0.7756}}]` |  |
| 768 | `0.5422` | Table 9, uint64 descending n = 100000, installed, median | data/v2/timing_output.md | `{{0.5422}} [0.5399, 0.5449]` |  |
| 769 | `0.5399` | Table 9, uint64 descending n = 100000, installed, lower quartile | data/v2/timing_output.md | `0.5422 [{{0.5399}}, 0.5449]` |  |
| 770 | `0.5449` | Table 9, uint64 descending n = 100000, installed, upper quartile | data/v2/timing_output.md | `0.5422 [0.5399, {{0.5449}}]` |  |
| 771 | `55.38` | Table 9, uint64 random n = 1000000, installed, median | data/v2/timing_output.md | `{{55.38}} [54.95, 55.7]` |  |
| 772 | `54.95` | Table 9, uint64 random n = 1000000, installed, lower quartile | data/v2/timing_output.md | `55.38 [{{54.95}}, 55.7]` |  |
| 773 | `55.7` | Table 9, uint64 random n = 1000000, installed, upper quartile | data/v2/timing_output.md | `55.38 [54.95, {{55.7}}]` |  |
| 774 | `8.604` | Table 9, uint64 ascending n = 1000000, installed, median | data/v2/timing_output.md | `{{8.604}} [8.508, 8.726]` |  |
| 775 | `8.508` | Table 9, uint64 ascending n = 1000000, installed, lower quartile | data/v2/timing_output.md | `8.604 [{{8.508}}, 8.726]` |  |
| 776 | `8.726` | Table 9, uint64 ascending n = 1000000, installed, upper quartile | data/v2/timing_output.md | `8.604 [8.508, {{8.726}}]` |  |
| 777 | `6.015` | Table 9, uint64 descending n = 1000000, installed, median | data/v2/timing_output.md | `{{6.015}} [5.994, 6.03]` |  |
| 778 | `5.994` | Table 9, uint64 descending n = 1000000, installed, lower quartile | data/v2/timing_output.md | `6.015 [{{5.994}}, 6.03]` |  |
| 779 | `6.03` | Table 9, uint64 descending n = 1000000, installed, upper quartile | data/v2/timing_output.md | `6.015 [5.994, {{6.03}}]` |  |
| 780 | `18.13` | Table 9, string random n = 100000, installed, median | data/v2/timing_output.md | `{{18.13}} [18.01, 18.26]` |  |
| 781 | `18.01` | Table 9, string random n = 100000, installed, lower quartile | data/v2/timing_output.md | `18.13 [{{18.01}}, 18.26]` |  |
| 782 | `18.26` | Table 9, string random n = 100000, installed, upper quartile | data/v2/timing_output.md | `18.13 [18.01, {{18.26}}]` |  |
| 783 | `9.02` | Table 9, string ascending n = 100000, installed, median | data/v2/timing_output.md | `{{9.02}} [9.011, 9.051]` |  |
| 784 | `9.011` | Table 9, string ascending n = 100000, installed, lower quartile | data/v2/timing_output.md | `9.02 [{{9.011}}, 9.051]` |  |
| 785 | `9.051` | Table 9, string ascending n = 100000, installed, upper quartile | data/v2/timing_output.md | `9.02 [9.011, {{9.051}}]` |  |
| 786 | `6.741` | Table 9, string descending n = 100000, installed, median | data/v2/timing_output.md | `{{6.741}} [6.734, 6.749]` |  |
| 787 | `6.734` | Table 9, string descending n = 100000, installed, lower quartile | data/v2/timing_output.md | `6.741 [{{6.734}}, 6.749]` |  |
| 788 | `6.749` | Table 9, string descending n = 100000, installed, upper quartile | data/v2/timing_output.md | `6.741 [6.734, {{6.749}}]` |  |
| 789 | `351.4` | Table 9, string random n = 1000000, installed, median | data/v2/timing_output.md | `{{351.4}} [349.5, 354.2]` |  |
| 790 | `349.5` | Table 9, string random n = 1000000, installed, lower quartile | data/v2/timing_output.md | `351.4 [{{349.5}}, 354.2]` |  |
| 791 | `354.2` | Table 9, string random n = 1000000, installed, upper quartile | data/v2/timing_output.md | `351.4 [349.5, {{354.2}}]` |  |
| 792 | `107.7` | Table 9, string ascending n = 1000000, installed, median | data/v2/timing_output.md | `{{107.7}} [107, 108.1]` |  |
| 793 | `107` | Table 9, string ascending n = 1000000, installed, lower quartile | data/v2/timing_output.md | `107.7 [{{107}}, 108.1]` |  |
| 794 | `108.1` | Table 9, string ascending n = 1000000, installed, upper quartile | data/v2/timing_output.md | `107.7 [107, {{108.1}}]` |  |
| 795 | `79.37` | Table 9, string descending n = 1000000, installed, median | data/v2/timing_output.md | `{{79.37}} [79.17, 79.96]` |  |
| 796 | `79.17` | Table 9, string descending n = 1000000, installed, lower quartile | data/v2/timing_output.md | `79.37 [{{79.17}}, 79.96]` |  |
| 797 | `79.96` | Table 9, string descending n = 1000000, installed, upper quartile | data/v2/timing_output.md | `79.37 [79.17, {{79.96}}]` |  |
| 798 | `131` | §9.5 bimodal counts, run 1, below 6.5 ms | data/v2/r1/r1_analysis.md | `below 6.5 ms: {{131}}` |  |
| 799 | `44` | §9.5 bimodal counts, run 1, at least 11.9 ms | data/v2/r1/r1_analysis.md | `at least 11.9 ms: {{44}}` |  |
| 800 | `26` | §9.5 bimodal counts, run 1, in between | data/v2/r1/r1_analysis.md | `in between: {{26}}` |  |
| 801 | `136` | §9.5 bimodal counts, run 2, below 6.5 ms | data/v2/r1/r1_analysis.md | `below 6.5 ms: {{136}}` |  |
| 802 | `35` | §9.5 bimodal counts, run 2, at least 11.9 ms | data/v2/r1/r1_analysis.md | `at least 11.9 ms: {{35}}` |  |
| 803 | `30` | §9.5 bimodal counts, run 2, in between | data/v2/r1/r1_analysis.md | `in between: {{30}}` |  |
| 804 | `6.5` | §9.5 bimodal threshold (ms) | data/v2/r1/r1_analysis.md | `below {{6.5}} ms` |  |
| 805 | `11.9` | §9.5 bimodal threshold (ms) | data/v2/r1/r1_analysis.md | `at least {{11.9}} ms` |  |
| 806 | `$13$--$95` | §9.5 (effects not from comparisons: installed vs copy on ascending int32, and the bimodal case, percent) | a: data/v2/timing_output.md; f: data/v2/summary_counts.txt; s: data/v2/summary_counts.txt | a = `{{0.8662}} [0.8657, 0.8669]`; f = `131, median {{6.2}} ms`; s = `44, median {{12.1}} ms` | `(100*(1-a), 100*(s/f-1))` |
| 807 | `17{,}650{,}796` | §10 (arrays checked, m = 4..8) | data/v2/r1/d1_equal_keys_check.txt | `TOTAL arrays {{17650796}}` |  |
| 808 | `35{,}951{,}687` | §10 (partition steps of the threshold-3 sort, sum over m = 4..8) | s0: data/v2/r1/d1_equal_keys_check.txt; s1: data/v2/r1/d1_equal_keys_check.txt; s2: data/v2/r1/d1_equal_keys_check.txt; s3: data/v2/r1/d1_equal_keys_check.txt; s4: data/v2/r1/d1_equal_keys_check.txt | s0 = `{{256}}`; s1 = `{{3125}}`; s2 = `{{62604}}`; s3 = `{{1408098}}`; s4 = `{{34477604}}` | `s0+s1+s2+s3+s4` |
| 809 | `0.012` | §11 (gap of the linear term at 10^6, measured minus model) | a: data/v2/r1/r1_analysis.md; b: data/v2/r1/rec_v2_1e6.txt | a = `n=1000000 inputs=50000 std::sort=24.1071 se=0.0016 variant=22.9932 se=0.0015 ratio=1.04844 se=0.00006 linear={{-0.2733}}`; b = `-0.28508` | `a - b` |
| 810 | `3\cdot10^{-8}` | §12 (probability of a tie among n 64-bit keys, n = 2^20 - 1) | a: data/v2/diag/depth_results_v2.csv | a = `{{1048575}},38,model1` | `a*(a-1)/2/2**64` |
| 811 | `202612041` | §12 base seed | code/sim/hazard_v2.cpp | `BASE_SEED = {{202612041}}ULL` |  |
| 812 | `202612042` | §12 base seed | code/sim/cmpstat_v2.cpp | `BASE_SEED = {{202612042}}ULL` |  |
| 813 | `202612043` | §12 base seed | code/sim/run_depth_v2.py | `BASE_SEED = {{202612043}}` |  |
| 814 | `202612044` | §12 base seed | code/sim/replicate_v2.py | `BASE_SEED = {{202612044}}` |  |
| 815 | `202612045` | §12 base seed | code/sim/equal_keys.cpp | `BASE_SEED = {{202612045}}ULL` |  |
| 816 | `202612046` | §12 base seed | code/sim/timing.cpp | `BASE_SEED = {{202612046}}ULL` |  |
| 817 | `202612047` | §12 base seed | code/sim/diag_model_v2.py | `BASE_SEED = {{202612047}}` |  |
| 818 | `202612048` | §12 base seed | code/sim/realsort_v2.cpp | `BASE_SEED = {{202612048}}ULL` |  |
| 819 | `202612049` | §12 base seed | code/sim/height_model_v2.cpp | `BASE_SEED = {{202612049}}ULL` |  |
| 820 | `202612050` | §12 base seed | code/sim/fb_v2.cpp | `BASE_SEED = {{202612050}}ULL` |  |
| 821 | `202612052` | §12 base seed | code/sim/leafstat_v2.cpp | `BASE_SEED = {{202612052}}ULL` |  |
| 822 | `10^6` | §12 (seed 10^6 (k+1) + r of checks_libs depth.cpp) | code/checks_libs/depth.cpp | `{{1000000}}ULL * (k + 1) + r` |  |
| 823 | `24.1071(16)` | Table 4, std::sort measured, n = 10^6 (pooled) | a: data/v2/r1/r1_analysis.md; sa: data/v2/r1/r1_analysis.md | a = `std::sort={{24.1071}} se=0.0016`; sa = `std::sort=24.1071 se={{0.0016}}` | `(a, sa)` |
| 824 | `22.9932(15)` | Table 4, variant measured, n = 10^6 (pooled) | a: data/v2/r1/r1_analysis.md; sa: data/v2/r1/r1_analysis.md | a = `variant={{22.9932}} se=0.0015`; sa = `variant=22.9932 se={{0.0015}}` | `(a, sa)` |
| 825 | `1.0484(1)` | Table 4 and §9.2, measured ratio, n = 10^6 (pooled, delta method) | a: data/v2/r1/r1_analysis.md; sa: data/v2/r1/r1_analysis.md | a = `ratio={{1.04844}} se=0.00006`; sa = `ratio=1.04844 se={{0.00006}}` | `(a, sa)` |
| 826 | `-0.2733(16)` | §9.2, measured linear term, n = 10^6, with se | a: data/v2/r1/r1_analysis.md; sa: data/v2/r1/r1_analysis.md | a = `linear={{-0.2733}} se=0.0016`; sa = `linear=-0.2733 se={{0.0016}}` | `(a, sa)` |
| 827 | `50{,}000` | Table 4 caption (inputs at 10^6) | data/v2/r1/r1_analysis.md | `n=1000000 inputs={{50000}}` |  |
| 828 | `28.1668(26)` | Table 4, std::sort measured, n = 10^7 (pooled) | a: data/v2/r1/r1_analysis.md; sa: data/v2/r1/r1_analysis.md | a = `std::sort={{28.1668}} se=0.0026`; sa = `std::sort=28.1668 se={{0.0026}}` | `(a, sa)` |
| 829 | `26.9392(24)` | Table 4, variant measured, n = 10^7 (pooled) | a: data/v2/r1/r1_analysis.md; sa: data/v2/r1/r1_analysis.md | a = `variant={{26.9392}} se=0.0024`; sa = `variant=26.9392 se={{0.0024}}` | `(a, sa)` |
| 830 | `1.0456(1)` | Table 4 and §9.2, measured ratio, n = 10^7 (pooled, delta method) | a: data/v2/r1/r1_analysis.md; sa: data/v2/r1/r1_analysis.md | a = `ratio={{1.04557}} se=0.00008`; sa = `ratio=1.04557 se={{0.00008}}` | `(a, sa)` |
| 831 | `-0.2769(26)` | §9.2, measured linear term, n = 10^7, with se | a: data/v2/r1/r1_analysis.md; sa: data/v2/r1/r1_analysis.md | a = `linear={{-0.2769}} se=0.0026`; sa = `linear=-0.2769 se={{0.0026}}` | `(a, sa)` |
| 832 | `20{,}000` | Table 4 caption (inputs at 10^7) | data/v2/r1/r1_analysis.md | `n=10000000 inputs={{20000}}` |  |
| 833 | `-0.2773` | §9.2, 95% interval of the linear term, n = 10^4, lower | data/v2/r1/r1_analysis.md | `ci95=[{{-0.2773}},-0.2702]` |  |
| 834 | `-0.2702` | §9.2, 95% interval of the linear term, n = 10^4, upper | data/v2/r1/r1_analysis.md | `ci95=[-0.2773,{{-0.2702}}]` |  |
| 835 | `-0.2812` | §9.2, 95% interval of the linear term, n = 10^5, lower | data/v2/r1/r1_analysis.md | `ci95=[{{-0.2812}},-0.2632]` |  |
| 836 | `-0.2632` | §9.2, 95% interval of the linear term, n = 10^5, upper | data/v2/r1/r1_analysis.md | `ci95=[-0.2812,{{-0.2632}}]` |  |
| 837 | `-0.2764` | §9.2, 95% interval of the linear term, n = 10^6, lower | data/v2/r1/r1_analysis.md | `ci95=[{{-0.2764}},-0.2701]` |  |
| 838 | `-0.2701` | §9.2, 95% interval of the linear term, n = 10^6, upper | data/v2/r1/r1_analysis.md | `ci95=[-0.2764,{{-0.2701}}]` |  |
| 839 | `-0.2820` | §9.2, 95% interval of the linear term, n = 10^7, lower | data/v2/r1/r1_analysis.md | `ci95=[{{-0.2820}},-0.2718]` |  |
| 840 | `-0.2718` | §9.2, 95% interval of the linear term, n = 10^7, upper | data/v2/r1/r1_analysis.md | `ci95=[-0.2820,{{-0.2718}}]` |  |
| 841 | `-0.2845` | §9.2, model linear term (rec), n = 10000 | data/v2/r1/r1_analysis.md | `model_linear(rec)={{-0.28445}}` |  |
| 842 | `-0.2850` | §9.2, model linear term (rec), n = 100000 | data/v2/r1/r1_analysis.md | `model_linear(rec)={{-0.28501}}` |  |
| 843 | `-0.2851` | §9.2, model linear term (rec), n = 1000000 | data/v2/r1/r1_analysis.md | `model_linear(rec)={{-0.28508}}` |  |
| 844 | `-0.2851` | §9.2, model linear term (rec), n = 10000000 | data/v2/r1/r1_analysis.md | `model_linear(rec)={{-0.28509}}` |  |
| 845 | `0.0118(16)` | §9.2, measured minus model linear term, n = 1000000 (se) | a: data/v2/r1/r1_analysis.md; b: data/v2/r1/r1_analysis.md; sa: data/v2/r1/r1_analysis.md | a = `linear={{-0.2733}} se=0.0016`; b = `model_linear(rec)={{-0.28508}}`; sa = `linear=-0.2733 se={{0.0016}}` | `(a - b, sa)` |
| 846 | `0.0082(26)` | §9.2, measured minus model linear term, n = 10000000 (se) | a: data/v2/r1/r1_analysis.md; b: data/v2/r1/r1_analysis.md; sa: data/v2/r1/r1_analysis.md | a = `linear={{-0.2769}} se=0.0026`; b = `model_linear(rec)={{-0.28509}}`; sa = `linear=-0.2769 se={{0.0026}}` | `(a - b, sa)` |
| 847 | `0.008` | §11 (gap at 10^7) | a: data/v2/r1/r1_analysis.md; b: data/v2/r1/r1_analysis.md | a = `linear={{-0.2769}}`; b = `model_linear(rec)={{-0.28509}}` | `a - b` |
| 848 | `-0.2769` | §1.1, §11 (most negative measured linear term, at 10^7) | data/v2/r1/r1_analysis.md | `linear={{-0.2769}}` |  |
| 849 | `28.1586` | Table 4, std::sort model (rec_v2), n = 10^7 | data/v2/r1/rec_v2_1e7.txt | `28.15861` |  |
| 850 | `26.9428` | Table 4, variant recurrence (rec_v2), n = 10^7 | data/v2/r1/rec_v2_1e7.txt | `26.94275` |  |
| 851 | `1.0451` | Table 4, ratio model, n = 10^7 | a: data/v2/r1/rec_v2_1e7.txt; b: data/v2/r1/rec_v2_1e7.txt | a = `28.15861`; b = `26.94275` | `a/b` |
| 852 | `1.0454` | §9.2 (fraction at n = 10^7) | data/v2/r1/r1_analysis.md | `ln n - 0.69) = {{1.0454}}, expansion` |  |
| 853 | `1.0447` | §9.2 (expansion at n = 10^7) | data/v2/r1/r1_analysis.md | `0.24/ln n) = {{1.0447}}` |  |
| 854 | `24.33(9)` | Table 3, 4.4.7, random, comparisons per key (mean, se; realsort_v2, 20 inputs) | a: data/v2/r1/realsort_v2.txt; sa: data/v2/r1/realsort_v2.txt | a = `real gcc 4.4.7        {{24.329}}    0.087        486575730      34.20     0.41      2/20`; sa = `real gcc 4.4.7        24.329    {{0.087}}        486575730      34.20     0.41      2/20` | `(a, sa)` |
| 855 | `25.93(8)` | Table 3, 4.5.0, random, comparisons per key (mean, se; realsort_v2, 20 inputs) | a: data/v2/r1/realsort_v2.txt; sa: data/v2/r1/realsort_v2.txt | a = `real gcc 4.5.0        {{25.930}}    0.078        518600201      37.00     0.00     20/20`; sa = `real gcc 4.5.0        25.930    {{0.078}}        518600201      37.00     0.00     20/20` | `(a, sa)` |
| 856 | `20/20` | Table 3, 4.5.0, random, inputs reaching the depth limit (realsort_v2) | data/v2/r1/realsort_v2.txt | `real gcc 4.5.0        25.930    0.078        518600201      37.00     0.00     {{20/20}}` |  |
| 857 | `24.04(7)` | Table 3, 4.8.2, random, comparisons per key (mean, se; realsort_v2, 20 inputs) | a: data/v2/r1/realsort_v2.txt; sa: data/v2/r1/realsort_v2.txt | a = `real gcc 4.8.2        {{24.036}}    0.068        480721235      32.85     0.27      0/20`; sa = `real gcc 4.8.2        24.036    {{0.068}}        480721235      32.85     0.27      0/20` | `(a, sa)` |
| 858 | `24.10(6)` | Table 3, 4.8.3, random, comparisons per key (mean, se; realsort_v2, 20 inputs) | a: data/v2/r1/realsort_v2.txt; sa: data/v2/r1/realsort_v2.txt | a = `real gcc 4.8.3        {{24.103}}    0.058        482052961      33.55     0.31      0/20`; sa = `real gcc 4.8.3        24.103    {{0.058}}        482052961      33.55     0.31      0/20` | `(a, sa)` |
| 859 | `18.37(1)` | Table 8, three-type model, simulated, n = 10000 (mean, se; height_model_v2) | a: data/v2/r1/height_model_v2.txt; sa: data/v2/r1/height_model_v2.txt | a = `n=10000 model=1 trials=20000 mean={{18.3718}}`; sa = `mean=18.3718 sd=1.3978 se={{0.0099}}` | `(a, sa)` |
| 860 | `25.73(1)` | Table 8, three-type model, simulated, n = 100000 (mean, se; height_model_v2) | a: data/v2/r1/height_model_v2.txt; sa: data/v2/r1/height_model_v2.txt | a = `n=100000 model=1 trials=20000 mean={{25.7349}}`; sa = `mean=25.7349 sd=1.4641 se={{0.0104}}` | `(a, sa)` |
| 861 | `33.21(3)` | Table 8, three-type model, simulated, n = 1000000 (mean, se; height_model_v2) | a: data/v2/r1/height_model_v2.txt; sa: data/v2/r1/height_model_v2.txt | a = `n=1000000 model=1 trials=3000 mean={{33.2090}}`; sa = `mean=33.2090 sd=1.5168 se={{0.0277}}` | `(a, sa)` |
| 862 | `40.71(6)` | Table 8, three-type model, simulated, n = 10000000 (mean, se; height_model_v2) | a: data/v2/r1/height_model_v2.txt; sa: data/v2/r1/height_model_v2.txt | a = `n=10000000 model=1 trials=600 mean={{40.7100}}`; sa = `mean=40.7100 sd=1.4694 se={{0.0600}}` | `(a, sa)` |
| 863 | `48.29(14)` | Table 8, three-type model, simulated, n = 100000000 (mean, se; height_model_v2) | a: data/v2/r1/height_model_v2.txt; sa: data/v2/r1/height_model_v2.txt | a = `n=100000000 model=1 trials=120 mean={{48.2917}}`; sa = `mean=48.2917 sd=1.5459 se={{0.1417}}` | `(a, sa)` |
| 864 | `17.40(1)` | Table 8, textbook model, simulated, n = 10000 (mean, se; height_model_v2) | a: data/v2/r1/height_model_v2.txt; sa: data/v2/r1/height_model_v2.txt | a = `n=10000 model=0 trials=20000 mean={{17.4035}}`; sa = `mean=17.4035 sd=1.2836 se={{0.0091}}` | `(a, sa)` |
| 865 | `24.37(1)` | Table 8, textbook model, simulated, n = 100000 (mean, se; height_model_v2) | a: data/v2/r1/height_model_v2.txt; sa: data/v2/r1/height_model_v2.txt | a = `n=100000 model=0 trials=20000 mean={{24.3711}}`; sa = `mean=24.3711 sd=1.3433 se={{0.0095}}` | `(a, sa)` |
| 866 | `31.46(3)` | Table 8, textbook model, simulated, n = 1000000 (mean, se; height_model_v2) | a: data/v2/r1/height_model_v2.txt; sa: data/v2/r1/height_model_v2.txt | a = `n=1000000 model=0 trials=3000 mean={{31.4627}}`; sa = `mean=31.4627 sd=1.3887 se={{0.0254}}` | `(a, sa)` |
| 867 | `38.62(6)` | Table 8, textbook model, simulated, n = 10000000 (mean, se; height_model_v2) | a: data/v2/r1/height_model_v2.txt; sa: data/v2/r1/height_model_v2.txt | a = `n=10000000 model=0 trials=600 mean={{38.6150}}`; sa = `mean=38.6150 sd=1.4236 se={{0.0582}}` | `(a, sa)` |
| 868 | `45.83(13)` | Table 8, textbook model, simulated, n = 100000000 (mean, se; height_model_v2) | a: data/v2/r1/height_model_v2.txt; sa: data/v2/r1/height_model_v2.txt | a = `n=100000000 model=0 trials=120 mean={{45.8333}}`; sa = `mean=45.8333 sd=1.3864 se={{0.1271}}` | `(a, sa)` |
| 869 | `600` | Table 8 caption (runs at 10^7) | data/v2/r1/height_model_v2.txt | `n=10000000 model=1 trials={{600}}` |  |
| 870 | `0.18` | Remark 7 (largest difference, three-type, at 10^4) | data/v2/r1/r1_analysis.md | `difference={{0.1818}}` |  |
| 871 | `0.08` | Remark 7 (difference, three-type, at 10^5) | data/v2/r1/r1_analysis.md | `difference={{0.0849}}` |  |
| 872 | `1.4` | Remark 7 (largest abs. difference in se from 10^6 on: three-type at 10^6) | data/v2/r1/r1_analysis.md | `difference=0.0390 ({{1.4}} se)` |  |
| 873 | `0.06` | Remark 7 (se of the simulated mean at 10^7, three-type) | data/v2/r1/height_model_v2.txt | `se={{0.0600}}` |  |
| 874 | `0.14` | Remark 7 (se of the simulated mean at 10^8, three-type) | data/v2/r1/height_model_v2.txt | `se={{0.1417}}` |  |
| 875 | `0.13` | Remark 7 (textbook, difference at 10^4) | data/v2/r1/r1_analysis.md | `difference={{0.1335}}` |  |
| 876 | `2.2` | Remark 7 (textbook, largest abs. difference in se from 10^5 on, at 10^5) | data/v2/r1/r1_analysis.md | `difference=0.0211 ({{2.2}} se)` |  |
| 877 | `1.61(7)` | Remark 7 (subarrays per fallback run, fb_v2) | a: data/v2/r1/fb_v2.txt; sa: data/v2/r1/fb_v2.txt | a = `subarrays {{1.606}} (se 0.067)`; sa = `subarrays 1.606 (se {{0.067}})` | `(a, sa)` |
| 878 | `35.7(18)` | Remark 7 (keys per fallback run, fb_v2) | a: data/v2/r1/fb_v2.txt; sa: data/v2/r1/fb_v2.txt | a = `elements {{35.73}} (se 1.77)`; sa = `elements 35.73 (se {{1.77}})` | `(a, sa)` |
| 879 | `85` | Remark 7 (largest subarray seen, fb_v2) | data/v2/r1/fb_v2.txt | `largest subarray seen {{85}}` |  |
| 880 | `0.1041` | §10 (partition steps per key, original) | data/v2/r1/leafstat_v2.txt | `steps                    {{0.104056}}` |  |
| 881 | `3.973` | §10 (swaps per key in the steps, original) | data/v2/r1/leafstat_v2.txt | `step swaps               {{3.972795}}` |  |
| 882 | `0.0952` | §10 (partition steps per key, patched = variant) | data/v2/r1/leafstat_v2.txt | `variant steps            {{0.095237}}` |  |
| 883 | `4.037` | §10 (swaps per key, patched = variant) | data/v2/r1/leafstat_v2.txt | `variant swaps            {{4.036606}}` |  |
| 884 | `0.19` | §10 (extra moves per key in the steps, 3 per swap; the net saving rounds to the same) | a: data/v2/r1/leafstat_v2.txt; b: data/v2/r1/leafstat_v2.txt | a = `step swaps               {{3.972795}}`; b = `variant swaps            {{4.036606}}` | `3*(b-a)` |
| 885 | `1.112` | §10 (comparisons saved per key) | data/v2/r1/leafstat_v2.txt | `total - variant          {{1.111618}}` |  |
| 886 | `0.385` | §10 (comparisons and moves saved per key in the final insertion pass) | a: data/v2/r1/leafstat_v2.txt; b: data/v2/r1/leafstat_v2.txt | a = `final pass cmps          {{3.689470}}`; b = `variant final pass cmps     {{3.304752}}` | `a-b` |
| 887 | `13` | as in the technical note, second meaning (Other libraries) | numbers/technical_note.tex | `13` |  |
| 888 | `35` | as in the technical note, second meaning (Comparisons, The cost, The three-type model) | numbers/technical_note.tex | `35` |  |
| 889 | `12` | as in the technical note, second meaning (Proofs for Section~\ref{sec:cost, Proofs for Section~\ref{sec:landing, The height, The linear term of the variant, The l) | numbers/technical_note.tex | `12` |  |
| 890 | `30` | as in the technical note, second meaning (Deviation from the model, Proofs for Section~\ref{sec:cost, Proofs for Section~\ref{sec:landing, The lower bound, The up) | numbers/technical_note.tex | `30` |  |
| 891 | `17` | as in the technical note, second meaning (Deviation from the model, Further data, Proofs for Section~\ref{sec:cost, The linear term of the variant) | numbers/technical_note.tex | `17` |  |
| 892 | `10` | as in the technical note, second meaning (Comparisons, Further data, Proofs for Section~\ref{sec:landing, The cost, The height, The linear term of the variant) | numbers/technical_note.tex | `10` |  |
| 893 | `102` | as in the technical note, second meaning (Exact checks) | numbers/technical_note.tex | `102` |  |
| 894 | `31` | as in the technical note, second meaning (Proofs for Section~\ref{sec:landing) | numbers/technical_note.tex | `31` |  |
| 895 | `1.1` | as in the technical note, second meaning (The lower bound) | numbers/technical_note.tex | `1.1` |  |
| 896 | `0.8` | as in the technical note, second meaning (The lower bound) | numbers/technical_note.tex | `0.8` |  |
| 897 | `0.7` | as in the technical note, second meaning (The lower bound) | numbers/technical_note.tex | `0.7` |  |
| 898 | `1.6` | as in the technical note, second meaning (The lower bound) | numbers/technical_note.tex | `1.6` |  |
| 899 | `100` | as in the technical note, second meaning (Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `100` |  |
| 900 | `0.06` | as in the technical note, second meaning (Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `0.06` |  |
| 901 | `20` | as in the technical note, second meaning (The linear term of the variant) | numbers/technical_note.tex | `20` |  |
| 902 | `200` | as in the technical note, second meaning (The linear term of the variant) | numbers/technical_note.tex | `200` |  |
| 903 | `15` | as in the technical note, second meaning (The linear term of the variant) | numbers/technical_note.tex | `15` |  |
| 904 | `5.2` | as in the technical note, second meaning (The linear term of the variant) | numbers/technical_note.tex | `5.2` |  |
| 905 | `2\cdot10^6` | as in the technical note, second meaning (Further data) | numbers/technical_note.tex | `2\cdot10^6` |  |
| 906 | `6\cdot10^5` | as in the technical note, second meaning (Further data) | numbers/technical_note.tex | `6\cdot10^5` |  |
| 907 | `2\cdot10^5` | as in the technical note, second meaning (Further data) | numbers/technical_note.tex | `2\cdot10^5` |  |
| 908 | `4\cdot10^3` | as in the technical note, second meaning (Further data) | numbers/technical_note.tex | `4\cdot10^3` |  |
| 909 | `1.6\cdot10^4` | as in the technical note, second meaning (Further data) | numbers/technical_note.tex | `1.6\cdot10^4` |  |
| 910 | `3.1926` | as in the technical note (Introduction, The height, The three-type model, front matter) | numbers/technical_note.tex | `3.1926` |  |
| 911 | `34` | as in the technical note (Comparisons, Introduction, The cost, The height, The three-type model) | numbers/technical_note.tex | `34` |  |
| 912 | `\tfrac83` | as in the technical note (The cost, The linear term of the variant, The recurrences evaluated by \code{rec.c, The step) | numbers/technical_note.tex | `\tfrac83` |  |
| 913 | `\tfrac34` | as in the technical note (Other libraries, Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `\tfrac34` |  |
| 914 | `64` | as in the technical note (History, Reproducibility) | numbers/technical_note.tex | `64` |  |
| 915 | `\tfrac12` | as in the technical note (Deviation from the model, Deviation weights, One partition step, Proofs for Section~\ref{sec:cost, Proofs for Section~\r) | numbers/technical_note.tex | `\tfrac12` |  |
| 916 | `\tfrac56` | as in the technical note (Deviation from the model, One partition step) | numbers/technical_note.tex | `\tfrac56` |  |
| 917 | `\tfrac23` | as in the technical note (One partition step, Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `\tfrac23` |  |
| 918 | `\frac23` | as in the technical note (One partition step) | numbers/technical_note.tex | `\frac23` |  |
| 919 | `\frac12` | as in the technical note (One partition step, The linear term of the variant) | numbers/technical_note.tex | `\frac12` |  |
| 920 | `\tfrac{7}{12}` | as in the technical note (The three-type model) | numbers/technical_note.tex | `\tfrac{7}{12}` |  |
| 921 | `\tfrac{12}{15}` | as in the technical note (The three-type model) | numbers/technical_note.tex | `\tfrac{12}{15}` |  |
| 922 | `4.3111` | as in the technical note (The three-type model) | numbers/technical_note.tex | `4.3111` |  |
| 923 | `2.9882` | as in the technical note (The three-type model) | numbers/technical_note.tex | `2.9882` |  |
| 924 | `2.2129` | as in the technical note (The three-type model) | numbers/technical_note.tex | `2.2129` |  |
| 925 | `3.9240817` | as in the technical note (The height) | numbers/technical_note.tex | `3.9240817` |  |
| 926 | `1.333` | as in the technical note (The height) | numbers/technical_note.tex | `1.333` |  |
| 927 | `3.9241` | as in the technical note (The height) | numbers/technical_note.tex | `3.9241` |  |
| 928 | `9.43` | as in the technical note (The height) | numbers/technical_note.tex | `9.43` |  |
| 929 | `60{,}000` | as in the technical note (The height) | numbers/technical_note.tex | `60{,}000` |  |
| 930 | `36` | as in the technical note (Other libraries in the ideal model) | numbers/technical_note.tex | `36` |  |
| 931 | `\tfrac{27}{35}` | as in the technical note (Other libraries in the ideal model) | numbers/technical_note.tex | `\tfrac{27}{35}` |  |
| 932 | `\tfrac{8}{35}` | as in the technical note (Other libraries in the ideal model) | numbers/technical_note.tex | `\tfrac{8}{35}` |  |
| 933 | `1.2232` | as in the technical note (The cost) | numbers/technical_note.tex | `1.2232` |  |
| 934 | `2.953` | as in the technical note (Proofs for Section~\ref{sec:cost, The cost) | numbers/technical_note.tex | `2.953` |  |
| 935 | `0.347` | as in the technical note (Proofs for Section~\ref{sec:cost, The cost) | numbers/technical_note.tex | `0.347` |  |
| 936 | `3.3138` | as in the technical note (Proofs for Section~\ref{sec:cost, The cost, The lower bound) | numbers/technical_note.tex | `3.3138` |  |
| 937 | `0.481` | as in the technical note (Proofs for Section~\ref{sec:cost, The cost) | numbers/technical_note.tex | `0.481` |  |
| 938 | `0.1203` | as in the technical note (The cost, The lower bound) | numbers/technical_note.tex | `0.1203` |  |
| 939 | `-0.6883` | as in the technical note (The cost) | numbers/technical_note.tex | `-0.6883` |  |
| 940 | `-0.28501` | as in the technical note (The cost) | numbers/technical_note.tex | `-0.28501` |  |
| 941 | `-0.28506` | as in the technical note (The cost) | numbers/technical_note.tex | `-0.28506` |  |
| 942 | `-0.28508` | as in the technical note (The cost) | numbers/technical_note.tex | `-0.28508` |  |
| 943 | `3.16\cdot10^5` | as in the technical note (The cost) | numbers/technical_note.tex | `3.16\cdot10^5` |  |
| 944 | `-4.3422` | as in the technical note (The cost) | numbers/technical_note.tex | `-4.3422` |  |
| 945 | `-4.3395` | as in the technical note (The cost) | numbers/technical_note.tex | `-4.3395` |  |
| 946 | `-0.28` | as in the technical note (Comparisons) | numbers/technical_note.tex | `-0.28` |  |
| 947 | `-0.69` | as in the technical note (Comparisons) | numbers/technical_note.tex | `-0.69` |  |
| 948 | `\frac{35}{34}` | as in the technical note (Comparisons) | numbers/technical_note.tex | `\frac{35}{34}` |  |
| 949 | `59` | as in the technical note (Proofs for Section~\ref{sec:landing) | numbers/technical_note.tex | `59` |  |
| 950 | `\frac1{24}` | as in the technical note (Proofs for Section~\ref{sec:landing) | numbers/technical_note.tex | `\frac1{24}` |  |
| 951 | `\frac5{24}` | as in the technical note (Proofs for Section~\ref{sec:landing) | numbers/technical_note.tex | `\frac5{24}` |  |
| 952 | `\frac{59}{6}` | as in the technical note (Proofs for Section~\ref{sec:landing) | numbers/technical_note.tex | `\frac{59}{6}` |  |
| 953 | `\frac{245}{6}` | as in the technical note (Proofs for Section~\ref{sec:landing) | numbers/technical_note.tex | `\frac{245}{6}` |  |
| 954 | `\frac15` | as in the technical note (Proofs for Section~\ref{sec:landing) | numbers/technical_note.tex | `\frac15` |  |
| 955 | `\tfrac16` | as in the technical note (Proofs for Section~\ref{sec:landing) | numbers/technical_note.tex | `\tfrac16` |  |
| 956 | `58` | as in the technical note (Proofs for Section~\ref{sec:cost, Proofs for Section~\ref{sec:landing) | numbers/technical_note.tex | `58` |  |
| 957 | `28` | as in the technical note (Further data, Proofs for Section~\ref{sec:landing) | numbers/technical_note.tex | `28` |  |
| 958 | `0.09` | as in the technical note (Proofs for Section~\ref{sec:landing) | numbers/technical_note.tex | `0.09` |  |
| 959 | `\tfrac{14}{15}` | as in the technical note (Proofs for Section~\ref{sec:landing) | numbers/technical_note.tex | `\tfrac{14}{15}` |  |
| 960 | `9.33` | as in the technical note (Proofs for Section~\ref{sec:landing) | numbers/technical_note.tex | `9.33` |  |
| 961 | `52.8` | as in the technical note (Proofs for Section~\ref{sec:landing) | numbers/technical_note.tex | `52.8` |  |
| 962 | `62` | as in the technical note (Proofs for Section~\ref{sec:landing) | numbers/technical_note.tex | `62` |  |
| 963 | `\frac34` | as in the technical note (Proofs for Section~\ref{sec:landing) | numbers/technical_note.tex | `\frac34` |  |
| 964 | `0.05` | as in the technical note (The lower bound) | numbers/technical_note.tex | `0.05` |  |
| 965 | `1.05` | as in the technical note (The lower bound) | numbers/technical_note.tex | `1.05` |  |
| 966 | `\tfrac14` | as in the technical note (Proofs for Section~\ref{sec:cost, The linear term of the variant, The lower bound) | numbers/technical_note.tex | `\tfrac14` |  |
| 967 | `\tfrac52` | as in the technical note (The linear term of the variant, The lower bound) | numbers/technical_note.tex | `\tfrac52` |  |
| 968 | `\frac52` | as in the technical note (The lower bound) | numbers/technical_note.tex | `\frac52` |  |
| 969 | `\tfrac7{12}` | as in the technical note (Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `\tfrac7{12}` |  |
| 970 | `1.06` | as in the technical note (Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `1.06` |  |
| 971 | `340` | as in the technical note (Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `340` |  |
| 972 | `\tfrac19` | as in the technical note (Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `\tfrac19` |  |
| 973 | `\tfrac1{16}` | as in the technical note (Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `\tfrac1{16}` |  |
| 974 | `1.159` | as in the technical note (Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `1.159` |  |
| 975 | `0.27` | as in the technical note (Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `0.27` |  |
| 976 | `0.73` | as in the technical note (Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `0.73` |  |
| 977 | `-0.04` | as in the technical note (Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `-0.04` |  |
| 978 | `0.4` | as in the technical note (Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `0.4` |  |
| 979 | `84` | as in the technical note (Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `84` |  |
| 980 | `276` | as in the technical note (Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `276` |  |
| 981 | `\tfrac8{51}` | as in the technical note (Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `\tfrac8{51}` |  |
| 982 | `\tfrac13` | as in the technical note (Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `\tfrac13` |  |
| 983 | `121` | as in the technical note (Proofs for Section~\ref{sec:cost, The linear term of the variant, The recurrences evaluated by \code{rec.c) | numbers/technical_note.tex | `121` |  |
| 984 | `14` | as in the technical note (Proofs for Section~\ref{sec:cost, The linear term of the variant, The recurrences evaluated by \code{rec.c) | numbers/technical_note.tex | `14` |  |
| 985 | `7.5` | as in the technical note (Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `7.5` |  |
| 986 | `8.5` | as in the technical note (Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `8.5` |  |
| 987 | `135` | as in the technical note (Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `135` |  |
| 988 | `11.5` | as in the technical note (Proofs for Section~\ref{sec:cost) | numbers/technical_note.tex | `11.5` |  |
| 989 | `\frac{12}{7}` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\frac{12}{7}` |  |
| 990 | `\frac57` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\frac57` |  |
| 991 | `\frac27` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\frac27` |  |
| 992 | `\frac{12}7` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\frac{12}7` |  |
| 993 | `\frac{12}{49}` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\frac{12}{49}` |  |
| 994 | `\frac{37}{49}` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\frac{37}{49}` |  |
| 995 | `\tfrac{37}{49}` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\tfrac{37}{49}` |  |
| 996 | `\tfrac{12}7` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\tfrac{12}7` |  |
| 997 | `\tfrac27` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\tfrac27` |  |
| 998 | `11` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `11` |  |
| 999 | `\frac1{10}` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\frac1{10}` |  |
| 1000 | `\tfrac1{10}` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\tfrac1{10}` |  |
| 1001 | `\tfrac{24}7` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\tfrac{24}7` |  |
| 1002 | `56` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `56` |  |
| 1003 | `\tfrac57` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\tfrac57` |  |
| 1004 | `\tfrac3{14}` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\tfrac3{14}` |  |
| 1005 | `\tfrac1{35}` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\tfrac1{35}` |  |
| 1006 | `\tfrac67` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\tfrac67` |  |
| 1007 | `\tfrac65` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\tfrac65` |  |
| 1008 | `\tfrac17` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\tfrac17` |  |
| 1009 | `18` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `18` |  |
| 1010 | `\tfrac{7307}{2205}` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\tfrac{7307}{2205}` |  |
| 1011 | `\tfrac{2619292}{105}` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\tfrac{2619292}{105}` |  |
| 1012 | `\frac{7307}{2205}` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\frac{7307}{2205}` |  |
| 1013 | `\frac83` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\frac83` |  |
| 1014 | `\frac{79}{35}` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `\frac{79}{35}` |  |
| 1015 | `9.8` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `9.8` |  |
| 1016 | `-0.8787` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `-0.8787` |  |
| 1017 | `10^{-10}` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `10^{-10}` |  |
| 1018 | `1000` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `1000` |  |
| 1019 | `-1.8\cdot10^{-29}` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `-1.8\cdot10^{-29}` |  |
| 1020 | `10^{-23}` | as in the technical note (The linear term of the variant) | numbers/technical_note.tex | `10^{-23}` |  |
| 1021 | `19` | as in the technical note (Further data) | numbers/technical_note.tex | `19` |  |
| 1022 | `20{,}141` | §10 (libstdc++ testsuite, expected passes before the patch) | data/libstdcxx_testsuite.txt | `before: {{20141}} expected passes` |  |
| 1023 | `20{,}141` | §10 (libstdc++ testsuite, expected passes after the patch) | data/libstdcxx_testsuite.txt | `after:  {{20141}} expected passes` |  |
| 1024 | `6{,}401` | §10 (25_algorithms, C++98/11/17/20, normal and debug mode, expected passes before the patch) | data/libstdcxx_testsuite.txt | `before: {{6401}} expected passes` |  |
| 1025 | `6{,}401` | §10 (25_algorithms, C++98/11/17/20, normal and debug mode, expected passes after the patch) | data/libstdcxx_testsuite.txt | `after:  {{6401}} expected passes` |  |
