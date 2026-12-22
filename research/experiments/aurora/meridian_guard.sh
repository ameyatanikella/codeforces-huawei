set -eu
d=research/experiments/aurora
while [ ! -e "$d/meridian_evidence.csv" ];do sleep 3;done
test "$(shasum -a 256 versions/compact/meridian2.cpp|cut -d ' ' -f1)" = 12e716184d6c1e85e79c0cdd6d1b3f58dd3953f1c64518f13e2dfa0cd3760ef9
python3 research/experiments/stride/releasecheck.py meridian2p
python3 $d/four.py meridian_guard bills 4.0 meridian:meridian2p
python3 $d/four.py meridian_cliffs cliffs 1.7 meridian:meridian2p
python3 $d/four.py meridian_density edges2 1.6 meridian:meridian2p
