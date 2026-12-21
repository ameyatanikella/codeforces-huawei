set -eu
bash build.sh stride
python3 runpost.py str1 seeds .48 islands stride stride:WIDTH=180:JUMP=18:DEPTH=12 stride:WIDTH=750:JUMP=6:DEPTH=24:DEG=14 stride:WIDTH=900:JUMP=5:DEG=5:LEN=77 stride:TOLL=.22:DRAG=0:OPEN=.125 stride:PAIR=4:BREADTH=.10:DEG=13:WIDTH=550:JUMP=8
