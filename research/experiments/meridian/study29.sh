set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-5}
python3 $D/stay.py run
python3 $D/gate.py python3 $D/stayfit.py
