set -euo pipefail
source low_power_check.sh
if [ "${1:-}" != --dry ];then bash splitcheck.sh;fi
arms=(counter binary s0=splitbeam:ASSIGN=0 s1=splitbeam s2=splitbeam:ASSIGN=2
    s3=splitbeam:ASSIGN=3 s4=splitbeam:ASSIGN=4 s5=splitbeam:ASSIGN=5 s6=splitbeam:ASSIGN=6
    s7=splitbeam:PER=1:EVERY=512 s8=splitbeam:PER=6:EVERY=4096 s9=splitbeam:HEAT=0:GUIDE=0
    s10=splitbeam:BEGIN=.63:EVERY=512 s11=splitbeam:PER=3:SPAN=30:EVERY=1024)
python3 cftrial.py split01 967213907 828203 "${arms[@]}" "$@"
if [ "${1:-}" != --dry ];then
 python3 pairedc.py split01 --control v27b
 python3 pairedc.py split01 --control counter
 python3 split_stats.py
fi
