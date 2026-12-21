set -eu
python3 assembly.py v0release v0assembly
bash audit36.sh v0release asan
bash ubsan.sh v0release
WORKERS=4 python3 bench.py stagecheck1 full shh v0assembly
python3 stats.py stagecheck1.csv
python3 verifyruns.py stagecheck1
