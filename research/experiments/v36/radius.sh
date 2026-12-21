set -eu
bash build.sh radius
python3 radstat.py
