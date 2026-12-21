set -euo pipefail
source low_power_check.sh
arms=(counter adjusted)
for p in 0 1;do
 for t in 0 1;do
  for a in 0 1;do
   arms+=("m$p$t$a=measured:PRICEC=$p:TARGETC=$t:REFRESHC=$a")
  done
 done
done
arms+=(m_static=measured:LAGC=0 m_size=measured:CLASSC=1 m_reverse=measured:ADAPT=-1 m_half=measured:ADAPT=.5 m_simple=measuredsimple m_fixed=measured:ADAPT=.75:CLASSC=2)
python3 cftrial.py reach01 3171843103 743471 "${arms[@]}" "$@"
if [ "${1:-}" != --dry ];then
 python3 pairedc.py reach01 --control counter
 python3 pairedc.py reach01 --control v27b
 python3 measuredstats.py reach01
fi
