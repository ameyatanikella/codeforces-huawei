set -eu
until [ -s mechanism.log ];do sleep 1;done
bash final_c.sh >final_c.log 2>&1
