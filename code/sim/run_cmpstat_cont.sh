#!/bin/bash
# More inputs for Table 4: cmpstat_v2_cont continues cmpstat_v2 at n = 10^6 (runs 700..49,999) and runs
# n = 10^7 (runs 0..19,999); same base seed as cmpstat_v2 (202612042). Run from the repository root
# after build.sh. Sequential; 12 threads (about 63 minutes).
set -e
D=data/v2/r1; L=data/v2/logs; TH=12
echo "start $(date -Is)"
OMP_NUM_THREADS=$TH bin/cmpstat_v2_cont 1000000 700 49300 $D/cmpstat_cont_1e6_700_49300.csv  >  $D/cmpstat_cont.txt 2>> $L/cmpstat_cont.err
echo "1e6 done $(date -Is)"
OMP_NUM_THREADS=$TH bin/cmpstat_v2_cont 10000000 0 20000 $D/cmpstat_cont_1e7_0_20000.csv    >> $D/cmpstat_cont.txt 2>> $L/cmpstat_cont.err
echo "1e7 done $(date -Is)"
