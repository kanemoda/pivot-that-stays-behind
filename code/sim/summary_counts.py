#!/usr/bin/env python3
# summary_counts: counts derived from stored result files, cited by numbers/NUMBERS.md.
#   kernel:  data/v2/reruns/kernel.csv (bin/kernel 4 12 9): number of cases (m, p) and of partition calls
#            (Section 9.1).
#   timing:  data/v2/timing_output.md (timing_analyze.py): configurations, timed repetitions per
#            configuration, verdicts patched vs original (Section 9.5, Table 9).
#   bimodal: data/v2/timing.csv: int32, descending, n = 10^6, patched: repetitions below 6.5 ms and at least
#            11.9 ms, and the median time of each group in ms, rounded to 0.1 ms (Section 9.5).
# No randomness. usage: python3 code/sim/summary_counts.py > data/v2/summary_counts.txt
import csv
import re
import statistics
from pathlib import Path

D = Path(__file__).resolve().parents[2] / 'data' / 'v2'

rows = list(csv.DictReader(open(D / 'reruns' / 'kernel.csv')))
cases = {(r['m'], r['p']) for r in rows}
ms = sorted({int(r['m']) for r in rows})
print('kernel (data/v2/reruns/kernel.csv): m = %d..%d, cases (m, p): %d, partition calls: %d'
      % (ms[0], ms[-1], len(cases), sum(int(r['count']) for r in rows)))

reps, verdicts = [], {}
for line in (D / 'timing_output.md').read_text().split('\n'):
    m = re.match(r'^\| (random|ascending|descending) \| (\d+) \| (\d+) \|.*\| (faster|slower|indistinguishable) \|', line)
    if m:
        reps.append(int(m.group(3)))
        verdicts[m.group(4)] = verdicts.get(m.group(4), 0) + 1
print('timing (data/v2/timing_output.md): configurations: %d, timed repetitions per configuration: %d to %d'
      % (len(reps), min(reps), max(reps)))
print('timing verdicts, patched vs original: faster %d, slower %d, indistinguishable %d'
      % (verdicts.get('faster', 0), verdicts.get('slower', 0), verdicts.get('indistinguishable', 0)))

t = [int(r['ns']) / 1e6 for r in csv.DictReader(open(D / 'timing.csv'))
     if r['key'] == 'int32' and r['order'] == 'descending' and r['n'] == '1000000' and r['version'] == 'patched']
fast = [x for x in t if x < 6.5]
slow = [x for x in t if x >= 11.9]
print('bimodal (data/v2/timing.csv; int32, descending, 10^6, patched): %d repetitions; below 6.5 ms: %d, '
      'median %.1f ms; at least 11.9 ms: %d, median %.1f ms'
      % (len(t), len(fast), statistics.median(fast), len(slow), statistics.median(slow)))
