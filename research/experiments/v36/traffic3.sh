set -eu
export WORKERS=4
bash tandem.sh >tandem2.log 2>&1
bash divide.sh >divide.log 2>&1
bash interleave.sh >interleave.log 2>&1
python3 rate.py isles2 >>interleave.log
