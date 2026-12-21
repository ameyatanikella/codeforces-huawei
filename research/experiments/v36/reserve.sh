set -euo pipefail
source low_power_check.sh
arms=(counter)
args=(BANK=0 PART=.86 BANK=2 BANK=3 BANK=4 BANK=5 BANK=6:AMOUNT=.5 PERIOD=32 PERIOD=2048 PART=1.:PERIOD=1024 PART=.45 FROM=.08 FROM=.55 PERIOD=64:FROM=.16:PART=1. AMOUNT=.32)
for j in "${!args[@]}";do arms+=("rv$j=wallet0:${args[j]}");done
python3 cftrial.py reserve01 4255030357 195331 "${arms[@]}" "$@"
if [ "${1:-}" != --dry ];then
 python3 pairedc.py reserve01 --control counter
 python3 pairedc.py reserve01 --control v27b
 python3 bankstats.py reserve01
fi
