set -eu
D=research/experiments/meridian
python3 $D/prepare.py mr09 & a=$!
python3 $D/prepare.py mr07 & b=$!
python3 $D/forge10.py compile
wait "$a"
wait "$b"
PYTHONPATH=$D python3 -c "from cpu import *;cpumany(published(['mr07','mr09']))"
