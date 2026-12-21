set -eu
bash cold.sh > cold.log 2>&1 || tail -10 cold.log
bash graphrepeat.sh > graphrepeat.log 2>&1
python3 deadline36.py graphfull graphredo > deadlines36.log
cat deadlines36.log
