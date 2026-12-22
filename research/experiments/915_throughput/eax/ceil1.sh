#!/bin/bash
cd /Users/ameya/Downloads/files/research/experiments/915_throughput/eax
./try.sh ils1 "UNITS=30 T0=.05 T1=.01 P1=.4" plain1/basic_s01_N497 plain1/sparse_s02_N406 hyp1/h000_N478 &
./try.sh ils1 "UNITS=30 T0=.1 T1=.02 P1=.4" plain1/basic_s01_N497 plain1/sparse_s02_N406 hyp1/h000_N478 &
./try.sh ils1 "UNITS=30 T0=.02 T1=.005 P1=.4" plain1/basic_s01_N497 plain1/sparse_s02_N406 hyp1/h000_N478 &
wait
