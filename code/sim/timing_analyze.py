#!/usr/bin/env python3
# timing_analyze: medians, bootstrap intervals and verdicts of Table 9 and Section 9.5 from the output of bin/timing.
# Reads data/v2/timing<TAG>.csv (one row per timed run; time in ns) and data/v2/timing_counts.csv (comparison
# counts of the separate, untimed counting run). Per configuration (key type, order, n): median time in ms of
# each version (original, patched, installed) with its interquartile range; the ratio patched/original of the
# medians with a 95% bootstrap interval (percentile, 10,000 resamples of the repetitions, the three times of a
# repetition kept together; numpy default_rng seeded with SEED); the same for installed/original; the verdict
# (faster / slower: interval entirely below / above 1, otherwise indistinguishable); and the mean
# comparisons / n of each version from the counting run.
# Output: markdown on stdout (saved as data/v2/timing_output.md, and data/v2/timing_output_run2.md for TAG = _run2).
#   usage: python3 code/sim/timing_analyze.py [TAG]     (TAG = _run2: the repeat run, timing_run2.csv)
import csv, sys
from collections import defaultdict
from pathlib import Path
import numpy as np

D = Path(__file__).resolve().parents[2] / 'data' / 'v2'
B, SEED = 10000, 20261204
V = ['original', 'patched', 'installed']
times = defaultdict(lambda: defaultdict(dict))
TAG = sys.argv[1] if len(sys.argv) > 1 else ''
for r in csv.DictReader(open(D / ('timing%s.csv' % TAG))):
    times[(r['key'], r['order'], int(r['n']))][int(r['rep'])][r['version']] = float(r['ns'])
cnt = defaultdict(lambda: defaultdict(list))
for r in csv.DictReader(l for l in open(D / 'timing_counts.csv') if not l.startswith('#')):
    cnt[(r['key'], r['order'], int(r['n']))][r['version']].append(int(r['comparisons']))
rng = np.random.default_rng(SEED)
order = {'random': 0, 'ascending': 1, 'descending': 2}
verdicts = []
for key in ['int32', 'uint64', 'string']:
    cfgs = sorted((c for c in times if c[0] == key), key=lambda c: (c[2], order[c[1]]))
    print('\n### %s\n' % key)
    print('| order | n | R | original median [IQR] ms | patched median [IQR] ms | installed median [IQR] ms | patched/original [95% CI] | installed/original [95% CI] | verdict (patched vs original) | cmp/n orig / patched / installed |')
    print('|---|---|---|---|---|---|---|---|---|---|')
    for c in cfgs:
        reps = sorted(times[c]); R = len(reps)
        T = np.array([[times[c][r][v] for v in V] for r in reps]) / 1e6   # ms, shape R x 3
        med = np.median(T, axis=0); q1, q3 = np.percentile(T, 25, axis=0), np.percentile(T, 75, axis=0)
        idx = rng.integers(0, R, size=(B, R))
        bm = np.median(T[idx], axis=1)                                     # B x 3 medians
        rp, ri = bm[:, 1] / bm[:, 0], bm[:, 2] / bm[:, 0]
        cp, ci = np.percentile(rp, [2.5, 97.5]), np.percentile(ri, [2.5, 97.5])
        verdict = 'faster' if cp[1] < 1 else ('slower' if cp[0] > 1 else 'indistinguishable')
        verdicts.append((c, verdict, med[1] / med[0], cp))
        cm = ' / '.join('%.3f' % (np.mean(cnt[c][v]) / c[2]) for v in V) + ' (%d input%s)' % (len(cnt[c]['original']), 's' if len(cnt[c]['original']) > 1 else '')
        f = lambda i: '%.4g [%.4g, %.4g]' % (med[i], q1[i], q3[i])
        print('| %s | %d | %d | %s | %s | %s | %.4f [%.4f, %.4f] | %.4f [%.4f, %.4f] | %s | %s |' %
              (c[1], c[2], R, f(0), f(1), f(2), med[1] / med[0], cp[0], cp[1], med[2] / med[0], ci[0], ci[1], verdict, cm))
print('\n### Verdicts (patched vs original)\n')
for v in ('faster', 'slower', 'indistinguishable'):
    print('- %s: %s' % (v, ', '.join('%s %s %d (%.3f)' % (c[0], c[1], c[2], r) for c, vv, r, cp in verdicts if vv == v) or 'none'))
