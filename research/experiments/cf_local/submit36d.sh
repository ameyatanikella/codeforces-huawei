set -euo pipefail
cd "$(dirname "$0")"
python3 prepare_linux.py v36c v36d
for std in 23 20;do
  bash linux.sh "$std" info
  bash linux.sh "$std" run v36d --tag submit36d --mode release --inputs research/tests/ex --workers 1 --shuffle 87331
  bash linux.sh "$std" verify submit36d --workers 1
done
