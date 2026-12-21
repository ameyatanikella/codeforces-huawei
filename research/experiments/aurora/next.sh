set -eu
d=research/experiments/aurora
while [ $(wc -l < "$d/test51.csv") -lt 1401 ];do sleep 1;done
python3 $d/validate.py test50 test51
bash $d/build.sh loom fix bill cap slide link safe weave weavetest
python3 $d/replayweave.py
bash $d/build.sh inspector fix bill cap slide link safe proofs
python3 $d/four.py audits bills 4.0 inspector
python3 $d/four.py bounds cliffs 1.7 summit:summitp repeat:summitp v38:v38_original v36d inspector
