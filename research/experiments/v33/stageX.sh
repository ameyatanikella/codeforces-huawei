set -e
until [ -s log11 ] && [ -s s11.csv ] && [ $(wc -l <s11.csv) -eq 246 ];do sleep 1;done
bash external.sh >external.log 2>&1
