set -eu
d=research/experiments/aurora
python3 $d/edge_cases.py
bash $d/build.sh pivotproof fix bill cap slide link safe smooth cross crossproof
python3 $d/xtest.py
bash $d/build.sh traverse fix bill cap slide link safe smooth cross
bash $d/build.sh tandem fix bill cap slide link safe cross
python3 $d/four.py cliffpack cliffs 1.7 compass:compassp
python3 $d/four.py edgescheck edges2 1.6 summit:summitp repeat:summitp panels:panelsp compass:compassp traverse
python3 $d/edges_summary.py
python3 $d/four.py cross50 dev50 1.75 summit:summitp repeat:summitp v36d v38:v38_original traverse tandem
