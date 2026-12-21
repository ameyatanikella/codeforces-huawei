set -eu
bash build.sh director director_mentor
export WORKERS=6
settings=(director director:MODEL=2:CORR=0:VIA=0 director:MODEL=5:SMOOTH=.25:EXPOSE=.9 director:MODEL=4:SMOOTH=.4:CORR=.26 director:MODEL=1:SMOOTH=1.4:EXPOSE=.78 director:MODEL=6:SMOOTH=.31:CORR=1.1:VIA=12 director:EXPOSE=0:SMOOTH=0:CORR=.8:VIA=10 director:SMOOTH=.43:JITTER=.24:CENTERS=1 director:SPAN=148:DEG=22:CAP=8:WIDTH=162 director:MODEL=7:SMOOTH=.49:CENTERS=3:VIA=15)
python3 mentorrun.py zones1 director_mentor "${settings[@]}"
python3 lessonstat.py zones1
python3 viewrun.py zones2 ledger .317 post36base preferences "${settings[@]}"
test "$(wc -l < zones2.csv)" -eq 1056
