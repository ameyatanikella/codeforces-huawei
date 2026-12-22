set -eu
D=research/experiments/oriel915
B=bin/oriel915
EXECDIR=$B/localprod SCORER=scorer python3 $D/bench.py full2 'mix807531:23,stress291635:23' default kagu dunlin surge
python3 $D/reliability.py full2 surge
python3 $D/reliability.py full1,full2 surge
