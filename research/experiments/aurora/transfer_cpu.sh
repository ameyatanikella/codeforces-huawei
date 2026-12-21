set -eu
d=research/experiments/aurora
while [ $(wc -l < "$d/varied.csv") -lt 1601 ];do sleep 2;done
python3 $d/validate.py test50 test51 holdout cross50 varied | tail -8
python3 $d/lab.py pilot aurora fix bill cap learn
python3 $d/lab.py pilotx fix bill cap slide link safe cross learn
python3 $d/measure.py summit v38_original v36d compass tandem:bin/stride/tandem.cpp pilot:bin/stride/pilot.cpp pilotx:bin/stride/pilotx.cpp
python3 $d/four.py transfer50 fresh50 1.7 summit:summit-cpu repeat:summit-cpu v38:v38_original-cpu v36d:v36d-cpu compass:compass-cpu tandem:tandem-cpu pilot:pilot-cpu pilotx:pilotx-cpu
python3 $d/validate.py test50 test51 holdout cross50 varied transfer50 | tail -8
python3 $d/compare_seeds.py panels/test50/holdout compass/test50/holdout tandem/cross50/transfer50
