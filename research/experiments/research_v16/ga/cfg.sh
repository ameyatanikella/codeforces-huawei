#!/bin/bash
cd "$(dirname "$0")"
for cfg in "8 0.8" "4 0.9"; do set -- $cfg
for f in fp/fa_0 fp/fb_0 hard/h00a_q2_027 hard/h09a_q2_030; do
GA_P=$1 GA_INIT=$2 ROUTE_TL=2 ROUTE_VERBOSE=1 ./ga < ../../research_v11/dev/$f.in > /tmp/o.out 2> o.log
echo "P=$1 init=$2 $f initbest=$(grep '^init pop' o.log | awk '{print $5}') $(../score ../../research_v11/dev/$f.in /tmp/o.out | tail -1) $(grep '^why' o.log | awk '{print "valid",$15,"better",$NF}')"
done; done
