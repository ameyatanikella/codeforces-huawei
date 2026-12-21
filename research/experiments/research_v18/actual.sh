set -eu
J=5 python3 bench.py actual fresh full 24 12345 solver_v17_submit solver_v18_submit
python3 summary.py solver_v17_submit solver_v18_submit actual
