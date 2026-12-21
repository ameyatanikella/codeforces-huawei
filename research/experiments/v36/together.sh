set -eu
bash build.sh together together_mentor
base=MODEL=4:SMOOTH=.4:CORR=.26:MINF=.00001:STAY=2:AROUND=1
settings=()
for opt in MIX=0 ROUND=0 ROUND=1 ROUND=1:DRAW=1:RECENT=1.15 ROUND=2 ROUND=2:COUPLE=1.3:OPTIONS=1 ROUND=3:DRAW=3 ROUND=4:DRAW=1 ROUND=4:DRAW=2 ROUND=4:DRAW=1:TRACE=0 ROUND=5:DRAW=1:SPAN=144 ROUND=5:DRAW=2:WIDTH=142:CAP=8 ROUND=2:FAVOR=.083:DRAW=4;do settings+=("together:$base:$opt");done
export WORKERS=6
python3 mentorrun.py epochzones together_mentor "${settings[@]}"
python3 lessonstat.py epochzones
python3 viewrun.py epochgain ledger .337 post36base preferences "openings:$base" "${settings[@]}"
test "$(wc -l < epochgain.csv)" -eq 1408
