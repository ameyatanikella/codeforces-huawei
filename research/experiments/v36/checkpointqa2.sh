set -eu
bash checkwin.sh v36
python3 paired36.py stagecheck1 v0assembly
python3 paired36.py coast1 vcurr
