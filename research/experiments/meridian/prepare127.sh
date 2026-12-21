set -eu
D=research/experiments/meridian
python3 $D/release11.py mr127
python3 $D/prelude.py mr127
python3 $D/same48.py mr127,axis,4
