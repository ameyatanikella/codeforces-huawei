set -eo pipefail
D=research/experiments/sparrow
bash "$D"/cadet_match.sh
python3 "$D"/flume.py flume build peafowl=53 heathhen=20 greylag=16
bash "$D"/aperture_train.sh >bin/sparrow/aperture_train.log 2>&1 || { echo "aperture data check"; tail -10 bin/sparrow/aperture_train.log; }
python3 "$D"/flume.py flume 0 2
