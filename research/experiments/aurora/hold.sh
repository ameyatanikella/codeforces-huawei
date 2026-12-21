set -eu
d=research/experiments/aurora
while [ ! -f "$d/bounds.csv" ] || [ $(wc -l < "$d/bounds.csv") -lt 401 ];do sleep 2;done
bash $d/ship.sh panels fix bill cap slide link safe
python3 $d/four.py holdout blind50 1.9 summit:summitp repeat:summitp v38:v38_original v36d panels:panelsp compass:compassp
python3 $d/validate.py test50 test51 holdout
python3 $d/four.py cuts bills 4.0 panels:panelsp compass:compassp
