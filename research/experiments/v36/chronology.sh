set -eu
bash build.sh chronology
export WORKERS=6
python3 viewrun.py fences1 ledger .306 post36base preferences chronology chronology:POLICY=59:AROUND=1:STAY=2 chronology:POLICY=11:AROUND=0:STAY=2:MINF=.003 chronology:POLICY=57:AROUND=4:STAY=5:MINF=.035 chronology:POLICY=8:AROUND=1:STAY=7:MINF=.08 chronology:POLICY=27:MINF=.059:STAY=1 chronology:POLICY=25:SPAN=152:AROUND=1:STAY=3:DEG=22 chronology:POLICY=15:AROUND=1:MINF=.034 chronology:POLICY=6:STAY=1:MINF=.054:AROUND=0
test "$(wc -l < fences1.csv)" -eq 968
