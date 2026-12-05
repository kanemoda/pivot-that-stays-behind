#!/usr/bin/env python3
# run_depth_v2: counts the inputs on which std::sort's depth limit L = 2 floor(log2 n) is reached (Table 5,
# n = 10^4; textbook model at n = 10^6, Section 9.3), by running bin/introsort_depth_v2 in parallel jobs.
# Variants: real (the library's partition step on random 64-bit keys), model1 (three-type model),
# model0 (textbook model, median of three with the pivot in its final place); the models simulate sizes only.
# Work: the list WORK below. Seeds: base seed BASE_SEED; trial k (0-based) of (variant, n) uses
# unit_seed(BASE_SEED, VID*2^56 + n_index*2^48 + k), unit_seed(b, i) = output number i+1 of splitmix64
# started at b (computed inside introsort_depth_v2), so its result depends only on k. The trials are cut
# into jobs of about JOB_SECONDS each (job size does not affect the results); jobs run --threads at a time,
# in any order; totals are integer sums and logs are written in job order, so all output except the
# "#time" lines is the same for any --threads. --scale F multiplies every trial count and job size by F.
# Output (DATA = data/v2, T = --tag): depth_results_v2<T>.csv (n,L,variant,trials,fallbacks,depth_histogram;
# histogram "d:count" of the largest depth of a partitioned subarray per trial, root at depth 0),
# runs_v2<T>/<variant>_<n>.log (raw output of every job), runs_v2<T>/summary.txt; stdout: one line per
# (variant, n) and a "#time" line (wall seconds). Run by code/sim/run_tables_4_5_6.sh.
#   usage: run_depth_v2.py --threads N [--scale F] [--tag T]
import argparse, math, os, subprocess, sys, time
from pathlib import Path

BASE_SEED = 202612043
BIN = str(Path(__file__).resolve().parents[2] / 'bin' / 'introsort_depth_v2')
DATA = Path(__file__).resolve().parents[2] / 'data' / 'v2'
NAME = 'run_depth_v2'
VID = {'real': 1, 'model1': 2, 'model0': 3}
JOB_SECONDS = 20.0     # nominal single-process length of one job in seconds, used only to size jobs
# measured single-process seconds per trial (only used to size jobs)
T_REAL = {10000: 3.1e-4, 100000: 4.0e-3, 1000000: 4.9e-2, 2**20 - 1: 5.2e-2, 2**20: 5.2e-2}
T_MODEL = {10000: 1.9e-5, 100000: 1.8e-4, 1000000: 1.85e-3, 2**20 - 1: 1.95e-3, 2**20: 1.95e-3}
# (n, n_index, variant, trials); n_index enters the seed (1: n = 10^4, 3: 10^6, 4: 2^20 - 1)
WORK = [(10000, 1, 'real', 1548384),
        (10000, 1, 'model1', 15483840),
        (1000000, 3, 'model0', 146880)]

def L_of(n): return 2 * (n.bit_length() - 1)

def parse(out):
    lines = out.strip().split('\n')
    x, y = lines[0].split('P(fallback)=')[1].split('=')[0].split('/')
    hist = {}
    for tok in lines[1].split()[1:]:
        d, c = tok.split(':'); hist[int(d)] = int(c)
    return int(x), int(y), hist

def run_variant(variant, n, ni, total, threads, scale, runs_dir):
    t1 = T_REAL[n] if variant == 'real' else T_MODEL[n]
    total = max(1, round(total * scale))
    per_job = max(1, round(JOB_SECONDS / t1 * scale))
    njobs = math.ceil(total / per_job)
    sizes = [min(per_job, total - j * per_job) for j in range(njobs)]
    first = [(VID[variant] << 56) + (ni << 48) + j * per_job for j in range(njobs)]
    L = L_of(n); start = time.time()
    outs = [None] * njobs; running = {}; nxt = 0
    while nxt < njobs or running:
        while nxt < njobs and len(running) < threads:
            if variant == 'real':
                args = [BIN, 'real', str(n), str(sizes[nxt]), str(BASE_SEED), str(first[nxt]), '0']
            else:
                args = [BIN, 'model', str(n), str(sizes[nxt]), str(BASE_SEED), str(first[nxt]), variant[-1]]
            running[nxt] = (args, subprocess.Popen(args, stdout=subprocess.PIPE, text=True)); nxt += 1
        done = None
        while done is None:
            for j, (args, p) in running.items():
                if p.poll() is not None: done = j; break
            else: time.sleep(0.05)
        args, p = running.pop(done)
        out, _ = p.communicate()
        if p.returncode != 0: sys.exit('job failed: ' + ' '.join(args))
        outs[done] = (args, out)
    trials = fb = 0; hist = {}
    with open(runs_dir / ('%s_%d.log' % (variant, n)), 'w') as logf:
        for j, (args, out) in enumerate(outs):
            logf.write('# job %d first_index %d: %s\n%s' % (j, first[j], ' '.join(args), out))
            x, y, h = parse(out)
            assert y == sizes[j]
            fb += x; trials += y
            for d, c in h.items(): hist[d] = hist.get(d, 0) + c
    assert trials == total
    assert fb == sum(c for d, c in hist.items() if d >= L)
    wall = time.time() - start
    print('%-6s n=%-8d jobs=%-4d trials=%-10d fallbacks=%-5d base_seed=%d' % (variant, n, njobs, trials, fb, BASE_SEED), flush=True)
    print('#time %s n=%d wall=%.1fs threads=%d' % (variant, n, wall, threads), flush=True)
    with open(runs_dir / 'summary.txt', 'a') as s:
        s.write('%s n=%d L=%d jobs=%d trials=%d fallbacks=%d base_seed=%d first_index=%d..%d\n' %
                (variant, n, L, njobs, trials, fb, BASE_SEED, first[0], first[0] + total - 1))
        s.write('#time %s n=%d wall=%.1fs threads=%d\n' % (variant, n, wall, threads))
    return dict(n=n, L=L, variant=variant, trials=trials, fallbacks=fb,
                hist=' '.join('%d:%d' % (d, hist[d]) for d in sorted(hist)))

def write_csv(rows, path):
    with open(path, 'w') as f:
        f.write('n,L,variant,trials,fallbacks,depth_histogram\n')
        for r in rows: f.write('%d,%d,%s,%d,%d,%s\n' % (r['n'], r['L'], r['variant'], r['trials'], r['fallbacks'], r['hist']))

def main(work=None):
    ap = argparse.ArgumentParser()
    ap.add_argument('--threads', type=int, required=True)
    ap.add_argument('--scale', type=float, default=1.0)
    ap.add_argument('--tag', default='')
    a = ap.parse_args()
    work = WORK if work is None else work
    runs_dir = DATA / ('runs_v2' + a.tag)
    os.makedirs(runs_dir, exist_ok=True)
    open(runs_dir / 'summary.txt', 'w').close()
    print('%s base_seed=%d scale=%g' % (NAME, BASE_SEED, a.scale), flush=True)
    rows = []
    for n, ni, variant, total in work:
        rows.append(run_variant(variant, n, ni, total, a.threads, a.scale, runs_dir))
        write_csv(rows, DATA / ('depth_results_v2%s.csv' % a.tag))

if __name__ == '__main__':
    main()
