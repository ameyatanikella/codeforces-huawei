set -eu
export WORKERS=6
python3 relief.py slope 363653383 6
bash build.sh beacon
for P in brief:0.604 regular:1.96;do
  name=${P%:*}
  python3 benchb.py "$name" "${P#*:}" slope stages adjusted beacon beacon:KEY=1:A=4.8:B=1.02:DIFF=.68 'credit:REWARD=0:CROWD=0:EARLY=2.3'
  python3 stats.py "$name.csv"
  python3 rate.py "$name"
done
python3 reliefstats.py brief regular
