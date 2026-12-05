#!/usr/bin/env python3
# r1_analyze: derived numbers of Sections 2.2, 7.1, 9.2, 9.5, Appendix G, Table 5, Table 8 and Remark 6,
# computed from existing result files (no randomness). Output: data/v2/r1/r1_analysis.md and the same text
# on stdout. Reads:
#   data/v2/cmpstat_v2.txt, data/v2/logs/cmpstat_v2.err, data/v2/r1/cmpstat_cont_*.csv,
#     data/v2/r1/rec_v2_1e6.txt, data/v2/r1/rec_v2_1e7.txt      linear term of std::sort (Table 4, Section 9.2)
#   data/checks_libs/depth_runs.csv                              mean depth per library (Section 7.1, Appendix G)
#   data/v2/hazard_v2_m*.txt, data/v2/logs/hazard_v2_m*.err      Remark 6
#   data/v2/timing_output.md, data/v2/timing.csv, data/v2/timing_run2.csv   Section 9.5
#   data/v2/r1/height_model_v2.txt                               Table 8
# The Table 5 counts (from data/v2/depth_results_v2.csv, data/v2/replication/, data/v2/diag/) and the formula
# values of Table 8 are typed into the code.
#   usage: python3 -B code/sim/r1_analyze.py      (paths are found from this file's location)
import csv, math, re, sys
from pathlib import Path
from decimal import Decimal, ROUND_HALF_UP

TOP = Path(__file__).resolve().parents[2]
D = TOP / 'data/v2'; R1 = D / 'r1'
out = []
def say(*a): out.append(' '.join(str(x) for x in a))
def rnd(x, d):
    return str(Decimal(repr(x)).quantize(Decimal(1).scaleb(-d), rounding=ROUND_HALF_UP))

# ---- linear term (comparisons/n) - (30/17) ln n of std::sort, 95% intervals (Section 9.2)
say('## E1: comparisons per key, std::sort and variant; linear term (comparisons/n) - (30/17) ln n')
say('')
K = 30 / 17
def load_cont(paths, n):
    a, b = [], []
    for p in paths:
        for row in csv.reader(l for l in open(p) if not l.startswith('#')):
            if row[0] == 'run': continue
            a.append(int(row[1]) / n); b.append(int(row[2]) / n)
    return a, b
def stats(x):
    k = len(x); m = sum(x) / k; v = sum((t - m) ** 2 for t in x) / (k - 1); return m, math.sqrt(v / k), k
rows = {}
txt = (D / 'cmpstat_v2.txt').read_text()
for n in [10000, 100000]:
    m = re.search(r'n=%d runs=(\d+)  std::sort ([\d.]+) \(se ([\d.]+)\)  variant ([\d.]+) \(se ([\d.]+)\)' % n, txt)
    rows[n] = dict(runs=int(m.group(1)), s=float(m.group(2)), sse=float(m.group(3)), v=float(m.group(4)), vse=float(m.group(5)))
    e = re.search(r'#se n=%d ratio ([\d.]+) se_ratio ([\d.]+)' % n, (D / 'logs/cmpstat_v2.err').read_text())
    rows[n]['r'], rows[n]['rse'] = float(e.group(1)), float(e.group(2))
for n, files in [(1000000, ['cmpstat_cont_1e6_0_700.csv', 'cmpstat_cont_1e6_700_49300.csv']), (10000000, ['cmpstat_cont_1e7_0_20000.csv'])]:
    paths = [R1 / f for f in files]
    if not all(p.exists() and p.stat().st_size > 0 for p in paths): continue
    a, b = load_cont(paths, n)
    ms, ses, k = stats(a); mv, sev, _ = stats(b)
    R = ms / mv; e2 = sum((x - R * y) ** 2 for x, y in zip(a, b))
    rows[n] = dict(runs=k, s=ms, sse=ses, v=mv, vse=sev, r=R, rse=math.sqrt(e2 / (k * (k - 1))) / mv)
recm = {}
for f in ['rec_v2_1e6.txt', 'rec_v2_1e7.txt']:
    p = R1 / f
    if p.exists():
        for l in p.read_text().split('\n'):
            m = re.match(r'^\s+(\d+) \|\s+([\d.]+)\s+(-?[\d.]+) \|\s+([\d.]+)\s+(-?[\d.]+) \|\s+(\S+)\s+(\S+) \|\s+([\d.]+)\s+(-?[\d.]+)$', l)
            if m: recm[int(m.group(1))] = dict(model=float(m.group(2)), mlt=float(m.group(3)), unif=float(m.group(4)), ult=float(m.group(5)),
                                               meas=m.group(6), measlt=m.group(7), var=float(m.group(8)), vlt=float(m.group(9)))
for n in sorted(rows):
    r = rows[n]; lt = r['s'] - K * math.log(n)
    ml = recm.get(n, {}).get('mlt', '')
    say('E1 n=%d inputs=%d std::sort=%.4f se=%.4f variant=%.4f se=%.4f ratio=%.5f se=%.5f linear=%.4f se=%.4f ci95=[%.4f,%.4f] model_linear(rec)=%s' % (
        n, r['runs'], r['s'], r['sse'], r['v'], r['vse'], r['r'], r['rse'], lt, r['sse'], lt - 1.96 * r['sse'], lt + 1.96 * r['sse'], ml))
say('')
for n in sorted(rows):
    if n in recm:
        lt = rows[n]['s'] - K * math.log(n)
        say('n=%d: measured minus model linear term %.4f = %.1f se' % (n, lt - recm[n]['mlt'], (lt - recm[n]['mlt']) / rows[n]['sse']))
say('')
for n in [10000, 100000, 1000000, 10000000]:
    L = math.log(n); fr = (K * L - 0.28) / (12 / 7 * L - 0.69); ex = 35 / 34 * (1 + 0.24 / L)
    say('n=%d: fraction (30/17 ln n - 0.28)/(12/7 ln n - 0.69) = %.4f, expansion 35/34 (1 + 0.24/ln n) = %.4f' % (n, fr, ex))
say('')

# MSVC depth budget in units of log2 n (Section 2.2, Table 2)
say('MSVC depth budget: about log_{4/3} n levels; per log2 n: 1/log2(4/3) = %.4f' % (1 / math.log2(4 / 3)))
say('')

# ---- mean depth per library and its growth per factor 10 in n (Section 7.1, Appendix G)
say('## E3: Section 7.1, mean depth (se) per library, per-run data checks_libs/results/depth_runs.csv')
say('')
Dd = {}
for line in (TOP / 'data/checks_libs/depth_runs.csv').read_text().split('\n')[1:]:
    if not line: continue
    f = line.rsplit(',', 6); Dd.setdefault((f[0], int(f[1])), []).append(int(f[5]))
for v in ['libc++ std::sort<int> (bitset partition)', 'libc++ std::sort, user comparator', 'MSVC STL std::sort', 'libstdc++ 13 std::sort']:
    ms = {}
    for n in [100000, 1000000, 10000000]:
        m, se, k = stats(Dd[(v, n)]); ms[n] = (m, se)
        say('%s n=%d runs=%d mean=%.3f se=%.4f' % (v, n, k, m, se))
    for a, b in [(100000, 1000000), (1000000, 10000000)]:
        say('%s increment %d->%d: se=%.4f' % (v, a, b, math.hypot(ms[a][1], ms[b][1])))
say('')

# ---- Table 5: fallback rates with binomial standard errors
say('## E3: Table 5, fallback rates with standard errors (binomial)')
say('')
for lab, k, N in [('1e4 real', 160, 1548384), ('1e4 model', 1459, 15483840), ('1e6 real', 402, 48960), ('1e6 model', 4264, 489600),
                  ('2^20-1 real', 418, 41580), ('2^20-1 model', 17060, 1663200), ('1e6 textbook', 79, 146880)]:
    p = k / N; se = math.sqrt(p * (1 - p) / N)
    say('%s: %d/%d = %.5f%% (se %.5f%%)' % (lab, k, N, 100 * p, 100 * se))
say('')

# ---- Remark 6: m P(p' = floor(s/2)) at p = M, divided by m^(1/3) - sqrt 17
say('## E3: Remark 6, m P(p\'=floor(s/2)) at p = M divided by (m^(1/3) - sqrt 17), with se')
say('')
for m in [1000, 4000, 16000]:
    l = [x for x in (D / ('hazard_v2_m%d.txt' % m)).read_text().split('\n') if re.match(r'^\s+%d\s' % (m // 2), x)][0].split()
    e = [x for x in (D / ('logs/hazard_v2_m%d.err' % m)).read_text().split('\n') if x.startswith('#se m=%d t=%d ' % (m, m // 2))][0]
    se = float(re.search(r"m\*P\(p'=M_s\) ([\d.]+)", e).group(1)); v = float(l[4]); den = m ** (1 / 3) - math.sqrt(17)
    say('m=%d: value %s se %.4f; ratio %.4f se %.4f' % (m, l[4], se, v / den, se / den))
say('')

# ---- Section 9.5: compact table of reductions; bimodal times (int32, descending, 10^6, patched)
say('## E5: running time, compact table (reduction = 100 (1 - t_patched/t_original), from the ratio of medians and its 95% bootstrap interval)')
say('')
cfg = {}; cur = None
for l in (D / 'timing_output.md').read_text().split('\n'):
    m = re.match(r'^### (\w+)', l)
    if m: cur = m.group(1); continue
    if re.match(r'^\| (random|ascending|descending) \|', l):
        c = [x.strip() for x in l.strip().strip('|').split('|')]; cfg[(cur, c[0], c[1])] = c
def red(cell):
    m = re.fullmatch(r'([\d.]+) \[([\d.]+), ([\d.]+)\]', cell); r, lo, hi = map(float, m.groups())
    return 100 * (1 - r), 100 * (1 - hi), 100 * (1 - lo)
say('| key | n | random: time reduction [95%] | random: comparison reduction | ascending: time reduction [95%] | descending: time reduction [95%] |')
say('|---|---|---|---|---|---|')
for key in ['int32', 'uint64', 'string']:
    for n in ['10000', '100000', '1000000']:
        if (key, 'random', n) not in cfg:
            say('| %s | %s | pending | pending | pending | pending |' % (key, n)); continue
        rr = red(cfg[(key, 'random', n)][6]); ra = red(cfg[(key, 'ascending', n)][6]); rd = red(cfg[(key, 'descending', n)][6])
        o, p_ = cfg[(key, 'random', n)][9].split(' / ')[:2]; cr = 100 * (1 - float(p_) / float(o))
        say('| %s | %s | %.1f [%.1f, %.1f] | %.1f (%s -> %s) | %.1f [%.1f, %.1f] | %.1f [%.1f, %.1f] |' % ((key, n) + rr + (cr, o, p_) + ra + rd))
say('')
for run, f in [('run 1 (Table 9)', 'timing.csv'), ('run 2', 'timing_run2.csv')]:
    t = [int(r['ns']) / 1e6 for r in csv.DictReader(open(D / f))
         if r['key'] == 'int32' and r['order'] == 'descending' and r['n'] == '1000000' and r['version'] == 'patched']
    fast = sum(1 for x in t if x < 6.5); slow = sum(1 for x in t if x >= 11.9)
    say('bimodal int32 descending 1e6 patched, %s: %d repetitions; below 6.5 ms: %d; at least 11.9 ms: %d; in between: %d; min %.2f max %.2f'
        % (run, len(t), fast, slow, len(t) - fast - slow, min(t), max(t)))
say('')

# ---- whether further result files of data/v2/r1/ are present
for f in ['realsort_v2.txt', 'height_model_v2.txt', 'fb_v2.txt', 'leafstat_v2.txt', 'rec_v2_1e7.txt', 'rec_v2_meas_1e6.txt']:
    p = R1 / f
    say('## file %s: %s' % (f, 'present' if p.exists() else 'missing'))
say('')
# Table 8: simulated mean height minus the formula of Remark 7, in standard errors
p = R1 / 'height_model_v2.txt'
if p.exists():
    say('## E3: Table 8, simulated mean height (se) and the formula of Remark 7')
    say('')
    form = {(1, 10000): 18.19, (1, 100000): 25.65, (1, 1000000): 33.17, (1, 10000000): 40.72, (1, 100000000): 48.30,
            (0, 10000): 17.27, (0, 100000): 24.35, (0, 1000000): 31.47, (0, 10000000): 38.64, (0, 100000000): 45.83}
    for l in p.read_text().split('\n'):
        m = re.match(r'n=(\d+) model=(\d) trials=(\d+) mean=([\d.]+) sd=([\d.]+) se=([\d.]+)', l)
        if m:
            n, mo, T, mean, sd, se = int(m.group(1)), int(m.group(2)), int(m.group(3)), float(m.group(4)), float(m.group(5)), float(m.group(6))
            f_ = form[(mo, n)]
            say('model=%d n=%d trials=%d mean=%.4f se=%.4f formula=%.2f difference=%.4f (%.1f se)' % (mo, n, T, mean, se, f_, mean - f_, (mean - f_) / se))
    say('')
(R1 / 'r1_analysis.md').write_text('# r1_analyze output (code/sim/r1_analyze.py)\n\n' + '\n'.join(out) + '\n')
print('\n'.join(out))
