#!/usr/bin/env python3
# replicate_v2: Table 5 at n = 10^6 (real, three-type model) and n = 2^20 - 1 (real), through run_depth_v2.py
# with the work WORK below, base seed BASE_SEED and its own output folder. Trial k of (variant, n) uses
# unit_seed(BASE_SEED, VID*2^56 + n_index*2^48 + k) (splitmix64, as in run_depth_v2.py), with VID real = 4,
# model1 = 5 and n_index 3 (10^6), 4 (2^20 - 1). The model entry of Table 5 at 2^20 - 1 is the larger run
# of diag_model_v2.py, not the model1 run at 2^20 - 1 here.
# Output: data/v2/replication/depth_results_v2.csv, runs_v2/*.log, runs_v2/summary.txt; stdout as
# run_depth_v2.py. Run by code/sim/run_tables_4_5_6.sh.
#   usage: replicate_v2.py --threads N [--scale F] [--tag T]
from pathlib import Path
import run_depth_v2 as R

BASE_SEED = 202612044
WORK = [(1000000, 3, 'real', 48960),
        (1000000, 3, 'model1', 489600),
        (2**20 - 1, 4, 'real', 41580),
        (2**20 - 1, 4, 'model1', 415800)]

R.BASE_SEED = BASE_SEED
R.NAME = 'replicate_v2'
R.DATA = Path(__file__).resolve().parents[2] / 'data' / 'v2' / 'replication'
R.BIN = str(Path(__file__).resolve().parents[2] / 'bin' / 'introsort_depth_v2')
R.VID = {'real': 4, 'model1': 5}
R.DATA.mkdir(parents=True, exist_ok=True)
R.main(work=WORK)
