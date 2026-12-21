set -e
until [ -s verify.log ] && tail -1 full.log|grep -q 2026;do sleep 1;done
python3 sample.py && python3 probes.py >probes.log 2>&1
