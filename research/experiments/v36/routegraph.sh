set -eu
bash build.sh shortcut timesel
python3 replay.py arcs1 ledger .20 shortcut:ROWS=1680 shortcut:ROWS=710 shortcut:ROWS=204 timesel:ROWS=640:FROM=35 timesel:ROWS=640:FROM=60 timesel:ROWS=640:FROM=8:TO=84 timesel:ROWS=940:FROM=42 timesel:ROWS=940:FROM=39:TO=96 timesel:ROWS=344:FROM=48 timesel:ROWS=344:FROM=78
