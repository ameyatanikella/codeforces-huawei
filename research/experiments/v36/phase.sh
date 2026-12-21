set -euo pipefail
python3 cftrial.py phase01 3426605291 301742 counter ph0=phase:SHIFT=0 ph1=phase ph2=phase:SHIFT=.078 ph3=phase:SHAPE=2 ph4=phase:SHAPE=3 ph5=phase:SHIFT=-.14 ph6=phase:SHIFT=0:CLOCK0=.1 ph7=phase:SHIFT=0:CLOCK0=-.1 "$@"
if [ "${1:-}" != '--dry' ];then
 python3 pairedc.py phase01 --control counter --arms ph0 ph1 ph2 ph3 ph4 ph5 ph6 ph7
fi
