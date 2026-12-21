set -eu
name=$1
d=research/experiments/tidepool
bash research/experiments/stride/check.sh ${name}mock
bash research/experiments/stride/gnu.sh $name
touch "bin/stride/$name.verified"
