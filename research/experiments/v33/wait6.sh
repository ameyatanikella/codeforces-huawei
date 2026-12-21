set -e
until [ -s projection.csv ];do sleep 2;done
bash s6.sh >log6 2>&1
