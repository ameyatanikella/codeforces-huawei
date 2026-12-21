set -e
bash flood.sh >flood.log 2>&1
bash rolling.sh >rolling.log 2>&1
