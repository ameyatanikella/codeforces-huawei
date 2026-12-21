set -e
until [ -s breakdownB.log ] && tail -1 confirmB.log |grep -q 2026; do sleep 1;done
bash fullC.sh >fullC.log 2>&1
bash s11.sh >log11 2>&1
