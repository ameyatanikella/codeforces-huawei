set -eu
python3 pairedc.py structure01 --control v36c
python3 pairedc.py structure01 --control studyc
python3 structural.py structure01
