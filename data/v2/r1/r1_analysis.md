# r1_analyze output (code/sim/r1_analyze.py)

## E1: comparisons per key, std::sort and variant; linear term (comparisons/n) - (30/17) ln n

E1 n=10000 inputs=40000 std::sort=15.9798 se=0.0018 variant=15.1014 se=0.0017 ratio=1.05817 se=0.00010 linear=-0.2737 se=0.0018 ci95=[-0.2773,-0.2702] model_linear(rec)=-0.28445
E1 n=100000 inputs=6000 std::sort=20.0447 se=0.0046 variant=19.0530 se=0.0044 ratio=1.05205 se=0.00021 linear=-0.2722 se=0.0046 ci95=[-0.2812,-0.2632] model_linear(rec)=-0.28501
E1 n=1000000 inputs=50000 std::sort=24.1071 se=0.0016 variant=22.9932 se=0.0015 ratio=1.04844 se=0.00006 linear=-0.2733 se=0.0016 ci95=[-0.2764,-0.2701] model_linear(rec)=-0.28508
E1 n=10000000 inputs=20000 std::sort=28.1668 se=0.0026 variant=26.9392 se=0.0024 ratio=1.04557 se=0.00008 linear=-0.2769 se=0.0026 ci95=[-0.2820,-0.2718] model_linear(rec)=-0.28509

n=10000: measured minus model linear term 0.0107 = 5.9 se
n=100000: measured minus model linear term 0.0128 = 2.8 se
n=1000000: measured minus model linear term 0.0118 = 7.3 se
n=10000000: measured minus model linear term 0.0082 = 3.2 se

n=10000: fraction (30/17 ln n - 0.28)/(12/7 ln n - 0.69) = 1.0579, expansion 35/34 (1 + 0.24/ln n) = 1.0562
n=100000: fraction (30/17 ln n - 0.28)/(12/7 ln n - 0.69) = 1.0520, expansion 35/34 (1 + 0.24/ln n) = 1.0509
n=1000000: fraction (30/17 ln n - 0.28)/(12/7 ln n - 0.69) = 1.0481, expansion 35/34 (1 + 0.24/ln n) = 1.0473
n=10000000: fraction (30/17 ln n - 0.28)/(12/7 ln n - 0.69) = 1.0454, expansion 35/34 (1 + 0.24/ln n) = 1.0447

MSVC depth budget: about log_{4/3} n levels; per log2 n: 1/log2(4/3) = 2.4094

## E3: Section 7.1, mean depth (se) per library, per-run data checks_libs/results/depth_runs.csv

libc++ std::sort<int> (bitset partition) n=100000 runs=200 mean=20.110 se=0.0633
libc++ std::sort<int> (bitset partition) n=1000000 runs=100 mean=25.990 se=0.0916
libc++ std::sort<int> (bitset partition) n=10000000 runs=20 mean=31.800 se=0.2575
libc++ std::sort<int> (bitset partition) increment 100000->1000000: se=0.1113
libc++ std::sort<int> (bitset partition) increment 1000000->10000000: se=0.2733
libc++ std::sort, user comparator n=100000 runs=200 mean=19.975 se=0.0573
libc++ std::sort, user comparator n=1000000 runs=100 mean=26.040 se=0.0909
libc++ std::sort, user comparator n=10000000 runs=20 mean=31.750 se=0.2798
libc++ std::sort, user comparator increment 100000->1000000: se=0.1075
libc++ std::sort, user comparator increment 1000000->10000000: se=0.2942
MSVC STL std::sort n=100000 runs=200 mean=18.270 se=0.0617
MSVC STL std::sort n=1000000 runs=100 mean=24.000 se=0.0841
MSVC STL std::sort n=10000000 runs=20 mean=29.850 se=0.2087
MSVC STL std::sort increment 100000->1000000: se=0.1043
MSVC STL std::sort increment 1000000->10000000: se=0.2250
libstdc++ 13 std::sort n=100000 runs=200 mean=25.845 se=0.1075
libstdc++ 13 std::sort n=1000000 runs=100 mean=33.170 se=0.1400
libstdc++ 13 std::sort n=10000000 runs=20 mean=40.350 se=0.3346
libstdc++ 13 std::sort increment 100000->1000000: se=0.1765
libstdc++ 13 std::sort increment 1000000->10000000: se=0.3627

## E3: Table 5, fallback rates with standard errors (binomial)

1e4 real: 160/1548384 = 0.01033% (se 0.00082%)
1e4 model: 1459/15483840 = 0.00942% (se 0.00025%)
1e6 real: 402/48960 = 0.82108% (se 0.04078%)
1e6 model: 4264/489600 = 0.87092% (se 0.01328%)
2^20-1 real: 418/41580 = 1.00529% (se 0.04892%)
2^20-1 model: 17060/1663200 = 1.02573% (se 0.00781%)
1e6 textbook: 79/146880 = 0.05379% (se 0.00605%)

## E3: Remark 6, m P(p'=floor(s/2)) at p = M divided by (m^(1/3) - sqrt 17), with se

m=1000: value 17.463 se 0.0926; ratio 2.9715 se 0.0158
m=4000: value 36.627 se 0.4919; ratio 3.1170 se 0.0419
m=16000: value 69.040 se 2.3451; ratio 3.2759 se 0.1113

## E5: running time, compact table (reduction = 100 (1 - t_patched/t_original), from the ratio of medians and its 95% bootstrap interval)

| key | n | random: time reduction [95%] | random: comparison reduction | ascending: time reduction [95%] | descending: time reduction [95%] |
|---|---|---|---|---|---|
| int32 | 10000 | 5.2 [4.9, 5.4] | 6.6 (16.110 -> 15.040) | 44.2 [44.1, 44.2] | 16.6 [16.6, 16.7] |
| int32 | 100000 | 4.9 [4.7, 5.1] | 4.6 (20.129 -> 19.204) | 46.8 [46.7, 46.9] | 19.7 [19.6, 19.9] |
| int32 | 1000000 | 4.9 [4.7, 5.1] | 4.4 (24.097 -> 23.032) | 46.2 [46.1, 46.2] | 19.6 [19.4, 19.7] |
| uint64 | 10000 | 3.7 [3.5, 3.9] | 5.2 (15.941 -> 15.106) | 30.9 [30.8, 31.2] | -2.9 [-3.0, -2.8] |
| uint64 | 100000 | 3.0 [2.7, 3.1] | 4.6 (20.034 -> 19.115) | 34.3 [34.1, 34.5] | -6.1 [-6.8, -5.9] |
| uint64 | 1000000 | 2.5 [2.2, 2.6] | 4.3 (23.984 -> 22.941) | 32.3 [32.1, 32.6] | -2.0 [-2.2, -1.7] |
| string | 10000 | pending | pending | pending | pending |
| string | 100000 | 4.8 [4.6, 5.1] | 5.3 (20.131 -> 19.060) | 36.3 [36.3, 36.3] | 3.8 [3.7, 3.8] |
| string | 1000000 | 4.4 [4.2, 4.7] | 4.5 (24.107 -> 23.032) | 35.2 [35.1, 35.3] | 3.3 [3.2, 3.4] |

bimodal int32 descending 1e6 patched, run 1 (Table 9): 201 repetitions; below 6.5 ms: 131; at least 11.9 ms: 44; in between: 26; min 6.12 max 12.14
bimodal int32 descending 1e6 patched, run 2: 201 repetitions; below 6.5 ms: 136; at least 11.9 ms: 35; in between: 30; min 6.09 max 12.13

## file realsort_v2.txt: present
## file height_model_v2.txt: present
## file fb_v2.txt: present
## file leafstat_v2.txt: present
## file rec_v2_1e7.txt: present
## file rec_v2_meas_1e6.txt: present

## E3: Table 8, simulated mean height (se) and the formula of Remark 7

model=1 n=10000 trials=20000 mean=18.3718 se=0.0099 formula=18.19 difference=0.1818 (18.4 se)
model=1 n=100000 trials=20000 mean=25.7349 se=0.0104 formula=25.65 difference=0.0849 (8.2 se)
model=1 n=1000000 trials=3000 mean=33.2090 se=0.0277 formula=33.17 difference=0.0390 (1.4 se)
model=1 n=10000000 trials=600 mean=40.7100 se=0.0600 formula=40.72 difference=-0.0100 (-0.2 se)
model=1 n=100000000 trials=120 mean=48.2917 se=0.1417 formula=48.30 difference=-0.0083 (-0.1 se)
model=0 n=10000 trials=20000 mean=17.4035 se=0.0091 formula=17.27 difference=0.1335 (14.7 se)
model=0 n=100000 trials=20000 mean=24.3711 se=0.0095 formula=24.35 difference=0.0211 (2.2 se)
model=0 n=1000000 trials=3000 mean=31.4627 se=0.0254 formula=31.47 difference=-0.0073 (-0.3 se)
model=0 n=10000000 trials=600 mean=38.6150 se=0.0582 formula=38.64 difference=-0.0250 (-0.4 se)
model=0 n=100000000 trials=120 mean=45.8333 se=0.1271 formula=45.83 difference=0.0033 (0.0 se)

