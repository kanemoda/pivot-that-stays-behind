#!/usr/bin/env python3
# diag_model_v2: three-type model at n = 2^20 - 1 with 4 x 415,800 = 1,663,200 trials, the model entry of
# Table 5 at that n, through run_depth_v2.py with base seed BASE_SEED and VID 6: trial k uses
# unit_seed(BASE_SEED, 6*2^56 + 4*2^48 + k) (splitmix64, as in run_depth_v2.py).
# Output: data/v2/diag/depth_results_v2.csv, data/v2/diag/runs_v2/; stdout as run_depth_v2.py.
#   usage: diag_model_v2.py --threads N [--scale F] [--tag T]
from pathlib import Path
import run_depth_v2 as R

BASE_SEED = 202612047
WORK = [(2**20 - 1, 4, 'model1', 4 * 415800)]
R.BASE_SEED = BASE_SEED
R.NAME = 'diag_model_v2'
R.DATA = Path(__file__).resolve().parents[2] / 'data' / 'v2' / 'diag'
R.BIN = str(Path(__file__).resolve().parents[2] / 'bin' / 'introsort_depth_v2')
R.VID = {'model1': 6}
R.DATA.mkdir(parents=True, exist_ok=True)
R.main(work=WORK)
