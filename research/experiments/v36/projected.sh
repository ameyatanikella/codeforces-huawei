set -eu
export WORKERS=${WORKERS:-4}
g++ -std=c++20 -O3 -march=native -Wall checkShelves.cpp -o "$D/checkShelves"
"$D/checkShelves"
python3 projection_example.py
bash build.sh trellis indexed expandCheck expandTrial
python3 testProjection.py shellcheck ledger 1.6 expandCheck:FREE=1:WIDTH=48 expandCheck:FREE=4:WIDTH=120:EXTRA=2048:DONOR=4 expandCheck:FREE=7:WIDTH=500:EXTRA=4096:DONOR=3
opt=()
for h in 1 2 3 4 5 6 ;do opt+=("expandTrial:FREE=$h");done
for h in DONOR=0 DONOR=1 DONOR=3 DONOR=4 PICK=0 PICK=2 PICK=3 PICK=4 PICK=5 PICK=6 WIDTH=30 WIDTH=165 WIDTH=500 EXTRA=384 EXTRA=3072 EXTRA=5376;do opt+=("expandTrial:$h");done
for h in FREE=2:WIDTH=34:DONOR=5 FREE=4:WIDTH=33:PICK=0 FREE=3:WIDTH=110:VARIETY=.08 FREE=6:WIDTH=33:PICK=5 FREE=5:WIDTH=21:PICK=4:JITTER=.15 FREE=3:WIDTH=21:PICK=6 FREE=1:WIDTH=7:EXTRA=3072 FREE=2:WIDTH=12:EXTRA=3072;do opt+=("expandTrial:$h");done
python3 testProjection.py projection1 ledger .84 "${opt[@]}"
python3 evidence_dp.py projection1 indexed >idx_stats.log
python3 evidence_dp.py shellcheck trellis >idx_check.log
head -6 idx_stats.log
