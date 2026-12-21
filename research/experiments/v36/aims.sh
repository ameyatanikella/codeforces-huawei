set -euo pipefail
source low_power_check.sh
arms=(counter a00=aims:LISTW=0:SIDEW=0 a01=aims:LISTW=0 a10=aims:SIDEW=0 a11=aims a_shift=aims:PRIORW=0 a_prior=aims:SHIFTW=0 a_reverse=aims:SHIFTW=-1:PRIORW=-1:SIDEW=-1 a_len=aims:LENGTHW=1 aimone aimlen statwalk aimslotb)
python3 cftrial.py aim02 2457493043 431147 "${arms[@]}" "$@"
if [ "${1:-}" != --dry ];then
  python3 pairedc.py aim02 --control counter
  python3 pairedc.py aim02 --control v27b
  python3 aims_stats.py
fi
