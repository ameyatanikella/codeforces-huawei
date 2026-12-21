set -e
d=research/experiments/aurora
bash $d/build.sh tide tide
python3 research/tools/cf_local.py generate bin/stride/inlet --siblings 4 --seed 21204581 -j 8
python3 $d/bench.py tide1 bin/stride/inlet 3 1.8 tide strict:tide,GAIN=.04,OPEN=.35,FINAL=.15 soft:tide,GAIN=.014,OPEN=1.8,FINAL=.72,FOCUS=.27 ridge:ridgep current:current
