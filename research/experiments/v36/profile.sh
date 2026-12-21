set -e
bash build.sh timing stages slim packstate packed
python3 bench.py cpu1 1.4 study0 timing stages slim packstate packed >cpu1.log
python3 totals.py cpu1 >cpu1.stat
