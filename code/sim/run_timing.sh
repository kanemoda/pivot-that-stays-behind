#!/bin/bash
# Running time (Table 9, Section 9.5).
#   nohup code/sim/run_timing.sh > data/v2/logs/run_timing.log 2>&1 &
# Refuses to start while another experiment of this repository runs; waits until the 1-minute load average
# is below 0.3 (checked every 30 s, at most 20 minutes; if it never is, runs anyway and says so); records
# load, CPU model, governor and current frequencies (read only). Then bin/timing pinned with taskset to
# core 2, budget BUDGET seconds for the timed part, and the separate, untimed counting run.
# Outputs: data/v2/timing.csv, data/v2/timing_counts.csv, data/v2/timing_machine.txt,
#          data/v2/logs/{timing.err,timing_count.err,timing_load.log,timing_freq.log}.
# TAG=_run2 (environment) appends _run2 to every output name and skips the counting run (a repeat of the
# timed run with the same binary).
set -u
TOP=$(cd "$(dirname "$0")/../.." && pwd)
cd "$TOP"
TAG=${TAG:-}
D=data/v2; L=data/v2/logs; S=$D/timing_machine$TAG.txt
CORE=2
BUDGET=${BUDGET:-2700}
procs=$(ps -eo pid,args | grep -E "bin/(hazard_v2|cmpstat_v2|introsort_depth_v2|equal_keys)|run_depth_v2\.py|replicate_v2\.py|diag_model_v2\.py|run_tables_4_5_6\.sh" | grep -v grep)
if [ -n "$procs" ]; then echo "other experiments still running, not starting:"; echo "$procs"; exit 1; fi
echo "no other experiment is running ($(date -Is))"
state() {
  echo "== $1 ($(date -Is))"
  echo "/proc/loadavg: $(cat /proc/loadavg)"
  grep -m1 "model name" /proc/cpuinfo
  echo "kernel: $(uname -r)"
  for c in /sys/devices/system/cpu/cpu[0-9]*; do
    echo "$(basename $c): governor=$(cat $c/cpufreq/scaling_governor 2>/dev/null) cur_freq_kHz=$(cat $c/cpufreq/scaling_cur_freq 2>/dev/null) max_freq_kHz=$(cat $c/cpufreq/scaling_max_freq 2>/dev/null)"
  done
  [ -r /sys/devices/system/cpu/cpufreq/boost ] && echo "boost: $(cat /sys/devices/system/cpu/cpufreq/boost)"
}
: > $L/timing_load$TAG.log
t0=$(date +%s); ok=0
while :; do
  l=$(cut -d' ' -f1 /proc/loadavg)
  echo "$(date -Is) load1=$l" >> $L/timing_load$TAG.log
  if awk -v l="$l" 'BEGIN { exit !(l < 0.3) }'; then ok=1; break; fi
  [ $(( $(date +%s) - t0 )) -ge 1200 ] && break
  sleep 30
done
waited=$(( $(date +%s) - t0 ))
{
  echo "compiler: $(g++ --version | head -n 1); timing built by build.sh: g++ -O2 -std=c++20"
  echo "pinned: taskset -c $CORE (core $CORE; its SMT sibling is cpu $((CORE + 6)), idle)"
  if [ $ok = 1 ]; then echo "C1: load average below 0.3 after ${waited} s of waiting"
  else echo "C1 WARNING: the load average did NOT fall below 0.3 within 20 minutes; timing was run anyway"; fi
  state "machine state before timing"
} > $S
( while :; do echo "$(date -Is) cpu$CORE cur_freq_kHz=$(cat /sys/devices/system/cpu/cpu$CORE/cpufreq/scaling_cur_freq) load1=$(cut -d' ' -f1 /proc/loadavg)"; sleep 60; done ) > $L/timing_freq$TAG.log &
FPID=$!
echo "timing run start $(date -Is)"
taskset -c $CORE bin/timing run $BUDGET > $D/timing$TAG.csv 2> $L/timing$TAG.err
rc=$?
kill $FPID
echo "timing run end $(date -Is) exit=$rc"
state "machine state after timing" >> $S
if [ -z "$TAG" ]; then
  taskset -c $CORE bin/timing count > $D/timing_counts.csv 2> $L/timing_count.err
  echo "count run end $(date -Is) exit=$?"
fi
