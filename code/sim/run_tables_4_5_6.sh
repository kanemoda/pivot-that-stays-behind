#!/bin/bash
# Runs behind Tables 4, 5 and 6 (hazard_v2, cmpstat_v2, run_depth_v2.py, replicate_v2.py), all threads,
# one program after the other (about 14 minutes on 12 threads). Run after build.sh:
#   nohup code/sim/run_tables_4_5_6.sh > data/v2/logs/run_tables_4_5_6.log 2>&1 &
# Outputs: data/v2/hazard_v2_m<m>.txt (+ logs/hazard_v2_m<m>.err: "#se" and "#time" lines),
#          data/v2/cmpstat_v2.txt (+ logs/cmpstat_v2.err), data/v2/depth_results_v2.csv, data/v2/runs_v2/,
#          data/v2/replication/depth_results_v2.csv, data/v2/replication/runs_v2/.
# SCALE multiplies the input counts of the fallback table (Table 5) only; 1 = the counts of the paper.
set -eu
TOP=$(cd "$(dirname "$0")/../.." && pwd)
PY=${PY:-python3}
TH=$(nproc)
SCALE=${SCALE:-1}
cd "$TOP"
D=data/v2; L=data/v2/logs
echo "start $(date -Is) threads=$TH scale=$SCALE"
# landing table: rows p = 0, m/4, M = m/2, 3m/4, m - 2 floor(sqrt m)
OMP_NUM_THREADS=$TH bin/hazard_v2 1000 2000000 0 250 500 750 938          > $D/hazard_v2_m1000.txt  2> $L/hazard_v2_m1000.err
OMP_NUM_THREADS=$TH bin/hazard_v2 4000 600000 0 1000 2000 3000 3874       > $D/hazard_v2_m4000.txt  2> $L/hazard_v2_m4000.err
OMP_NUM_THREADS=$TH bin/hazard_v2 16000 200000 0 4000 8000 12000 15748    > $D/hazard_v2_m16000.txt 2> $L/hazard_v2_m16000.err
echo "hazard done $(date -Is)"
# measured comparisons table
: > $D/cmpstat_v2.txt; : > $L/cmpstat_v2.err
OMP_NUM_THREADS=$TH bin/cmpstat_v2 10000 40000   >> $D/cmpstat_v2.txt 2>> $L/cmpstat_v2.err
OMP_NUM_THREADS=$TH bin/cmpstat_v2 100000 6000   >> $D/cmpstat_v2.txt 2>> $L/cmpstat_v2.err
OMP_NUM_THREADS=$TH bin/cmpstat_v2 1000000 700   >> $D/cmpstat_v2.txt 2>> $L/cmpstat_v2.err
echo "cmpstat done $(date -Is)"
# fallback table
$PY -B code/sim/run_depth_v2.py --threads $TH --scale $SCALE > $L/run_depth_v2.log
echo "run_depth_v2 done $(date -Is)"
$PY -B code/sim/replicate_v2.py --threads $TH --scale $SCALE > $L/replicate_v2.log
echo "replicate_v2 done $(date -Is)"
echo "end $(date -Is)"
