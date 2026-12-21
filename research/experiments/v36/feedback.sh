set -eu
bash build.sh feedback
export WORKERS=6
python3 bench.py motion1 1.64 wave0,trial2,delta3 stages current vstar feedback:KEY=1:A=5:B=1.15 feedback:KEY=1:A=7.2:B=1.23:DIFF=.77 feedback:KEY=2:A=5.2:B=1.37 feedback:KEY=3:A=4.2:B=1.57 feedback:KEY=3:A=6.7:B=1.61:DIFF=.69 feedback:KEY=2:A=4.1:B=1.22:C=.05 feedback:KEY=3:A=4.9:B=1.97:C=.034 feedback:KEY=1:A=4.8:B=1.02:DIFF=.68
python3 measurecuts.py motion1 >motion1.log
python3 stats.py motion1.csv
SHORT=1 python3 strata.py motion1 feedback
python3 totals.py motion1
