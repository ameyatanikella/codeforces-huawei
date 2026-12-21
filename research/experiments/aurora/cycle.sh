set -eu
d=research/experiments/aurora
while [ $(wc -l < "$d/test50.csv") -lt 1601 ];do sleep 2;done
python3 $d/slices.py
python3 $d/families.py
bash $d/build.sh same fix bill cap slide link safe replay
python3 $d/recheck.py
bash $d/build.sh glider fix bill cap slide link safe smooth fast
bash $d/build.sh forge fix bill cap slide link safe fast recycle
bash $d/build.sh stratus aurora fix bill cap slide link safe smooth fast recycle
python3 $d/four.py test51 dev50 1.7 summit:summitp repeat:summitp v38:v38_original v36d glider forge stratus
