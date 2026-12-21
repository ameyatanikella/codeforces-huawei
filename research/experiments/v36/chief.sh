set -eu
bash build.sh chief firstpick
WORKERS=6 python3 benchb.py chef1 1.876 wave2,trial1,kelp4 adjusted counter firstpick:POLICY=0 firstpick firstpick:POLICY=14 chief:MODEL=4:SMOOTH=.4:CORR=.26:MINF=.00001:STAY=2:AROUND=1 chief:MODEL=4:SMOOTH=.4:CORR=.26:POLICY=0 chief:MODEL=4:SMOOTH=.4:CORR=.26 chief:MODEL=5:SMOOTH=.25:EXPOSE=.9:POLICY=0 chief:MODEL=7:SMOOTH=.31:POLICY=14:WIDTH=175:SPAN=130:CAP=7 chief:MODEL=1:SMOOTH=1.4:EXPOSE=.78:POLICY=14
python3 stats.py chef1.csv
python3 compact36.py chef1
python3 rates2.py chef1
SHORT=1 python3 strata.py chef1 chief
