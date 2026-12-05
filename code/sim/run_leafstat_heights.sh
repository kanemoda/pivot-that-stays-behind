#!/bin/bash
# Runs one after another (from the repository root, after build.sh; about 6 minutes on 12 threads):
#   leafstat_v2 (leaves and swaps of the real step, Section 10), then rec_v2 with the measured mean index of
#   the maximum (Table 4 at 10^7); realsort_v2 (Table 3), height_model_v2 (Table 8), fb_v2 (Remark 7).
set -e
D=data/v2/r1; L=data/v2/logs; TH=12
echo "start $(date -Is)"
OMP_NUM_THREADS=$TH bin/leafstat_v2 1000000 20000 $D/leafstat_mu.txt > $D/leafstat_v2.txt 2> $L/leafstat_v2.err
echo "leafstat_v2 done $(date -Is)"
bin/rec_v2 10000000 $D/leafstat_mu.txt > $D/rec_v2_1e7.txt
bin/rec_v2 1000000 $D/leafstat_mu.txt > $D/rec_v2_meas_1e6.txt
echo "rec_v2 done $(date -Is)"
bin/realsort_v2 1000000 20 $D/realsort_v2_inputs.csv > $D/realsort_v2.txt
echo "realsort_v2 done $(date -Is)"
: > $D/height_model_v2.txt; : > $L/height_model_v2.err
for model in 1 0; do
  for nt in "10000 20000" "100000 20000" "1000000 3000" "10000000 600" "100000000 120"; do
    set -- $nt
    OMP_NUM_THREADS=$TH bin/height_model_v2 $1 $2 $model >> $D/height_model_v2.txt 2>> $L/height_model_v2.err
  done
done
echo "height_model_v2 done $(date -Is)"
OMP_NUM_THREADS=$TH bin/fb_v2 1000000 60000 > $D/fb_v2.txt 2> $L/fb_v2.err
echo "fb_v2 done $(date -Is)"
