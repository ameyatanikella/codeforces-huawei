set -euo pipefail
python3 cftrial.py onset01 544952037 668150 adjusted counter blue0 blue1 blue2    O0=onset:DYNAMIC=0 O1=onset:DYNAMIC=0:STATIC=.35 O2=onset:DYNAMIC=0:STATIC=.245    O3=onset O4=onset:DYNAMIC=2:GOAL=.31 O5=onset:DYNAMIC=3:GOAL=.147    O6=onset:TRAVEL=1 O7=onset:DYNAMIC=0:TRAVEL=1    O8=nominal O9=nominal:TRAVEL=1 O10=nominal:DYNAMIC=0:STATIC=.245    --suite legacy --siblings 2 "$@"
if [ "${1:-}" != '--dry' ];then
 python3 pairedc.py onset01 --control v36
 python3 pairedc.py onset01 --control v27b
fi
