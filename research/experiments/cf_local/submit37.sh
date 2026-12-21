set -euo pipefail
cd "$(dirname "$0")"
python3 prepare_linux.py v36d v37
for std in 20 23;do
  bash linux.sh "$std" info
  bash linux.sh "$std" run v37 v36d --tag submit37 --mode release --inputs research/tests/ex --workers 1 --shuffle 87331
  bash linux.sh "$std" verify submit37 --workers 1
done
