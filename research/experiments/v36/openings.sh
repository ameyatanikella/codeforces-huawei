set -eu
bash build.sh openings_mentor openings pitch
export WORKERS=6
base=MODEL=4:SMOOTH=.4:CORR=.26
settings=()
for j in 0 2 4 6 12 14 30 62 127 128;do settings+=("openings:$base:POLICY=$j");done
settings+=("openings:$base:MINF=.00001:STAY=2:AROUND=1" "openings:MODEL=7:SMOOTH=.43:POLICY=30:CAP=8:WIDTH=188")
python3 mentorrun.py rangeview openings_mentor "${settings[@]}"
python3 lessonstat.py rangeview
python3 viewrun.py rangegain ledger .321 post36base preferences pitch pitch:POLICY=4 pitch:POLICY=2 pitch:POLICY=14 pitch:POLICY=128 "${settings[@]}"
test "$(wc -l < rangegain.csv)" -eq 1672
