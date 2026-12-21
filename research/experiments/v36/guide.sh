set -e
bash build.sh guided
python3 bench.py guid1 1.6 study2,study3 rapid guided guided:LA=0 guided:IN=0:LA=1 guided:IN=.54:LA=.46:ONSET=.52 guided:IN=.85:LA=.85:FAV=.12:SIGNAL=.7 >guid1.log
