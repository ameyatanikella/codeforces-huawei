set -eu
bash build.sh terrain
export WORKERS=6
python3 viewrun.py hills1 ledger .308 post36base preferences terrain terrain:THIN=2:LANES=6:HOPS=9 terrain:THIN=0:LANES=12:HOPS=13:OPT=1:SPAN=82 terrain:THIN=3:LANES=24:HOPS=17:SOFT=0:SPAN=74 terrain:THIN=5:LANES=5:HOPS=28:SOFT=2:OPT=.44:NOISE2=.13:SPAN=56 terrain:LANES=12:HOPS=21:THIN=3:SOFT=5:CHARGE=.048:SPAN=46 terrain:ROOT=0:SOFT=8:OPT=.62:SPAN=83:CHARGE=.062 terrain:OPT=.14:FATIGUE=0:RANDOM=11:SOFT=1:SPAN=77:NOISE2=.05
test "$(wc -l < hills1.csv)" -eq 880
