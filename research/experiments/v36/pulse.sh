set -euo pipefail
source low_power_check.sh
python3 cftrial.py pulse01 704183047 518517 counter p0=pulse:ALLOW=0:STRAND=267733 p1=pulse p2=pulse:ALLOW=2:STRAND=106319 p3=pulse:ALLOW=2:STRAND=778301:BLOCK=8192 "$@"
if [ "${1:-}" != --dry ];then
    python3 pairedc.py pulse01 --control counter --arms p0 p1 p2 p3
    python3 pulse_stats.py pulse01
fi
