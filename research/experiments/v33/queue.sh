set -eu
until [ $(wc -l <confirm.csv) -eq 511 ];do sleep 2;done
bash runfull.sh >full.log 2>&1
