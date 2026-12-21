set -eu
d=research/experiments/landfall
python3 $d/four.py halves delta50 0.85 tempo:temporelease-cpu eddy:eddyfinal-cpu canal:canalfinal-cpu
python3 $d/audit.py halves
python3 $d/starts.py
