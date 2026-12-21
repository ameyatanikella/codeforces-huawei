set -eu
bash build.sh spectra
export WORKERS=6
python3 prism.py trace3 1.83 study2,wave3 vstar stages spectra:PAST=-4 spectra:PAST=2.7 spectra:RATE=2.46:COLD=.074
python3 stats.py trace3.csv
python3 totals.py trace3
SHORT=1 python3 strata.py trace3 spectra
for arm in spectra:PAST=-4 spectra:PAST=2.7 spectra:RATE=2.46:COLD=.074;do
 echo "$arm";python3 telemetry.py trace3 "$arm"
done
g++ -O3 -march=native -std=c++20 -Wall density.cpp -o "$D/density"
python3 density.py trace3 >density.log
