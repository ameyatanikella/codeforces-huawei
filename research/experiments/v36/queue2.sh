set -eu
bash routegraph.sh >routegraph.log 2>&1
bash islands.sh >islands.log 2>&1
python3 gen.py delta 362341967 4
BINDIR="$D" python3 ../v27/shift.py 36387 8
BINDIR="$D" python3 ../v27/axes.py 36387 6
