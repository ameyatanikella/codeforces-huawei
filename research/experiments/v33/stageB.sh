set -e
until [ -s s10.csv ] && [ $(wc -l <s10.csv) -eq 246 ];do sleep 1;done
bash fullB.sh >fullB.log 2>&1
bash confirmB.sh >confirmB.log 2>&1
