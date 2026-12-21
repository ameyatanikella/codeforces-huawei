set -eu
D=research/experiments/meridian
python3 $D/stress.py traits:80315:3 spread:90531:3
python3 $D/design.py dag:65037:3
