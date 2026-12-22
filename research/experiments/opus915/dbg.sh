#!/bin/bash
# dbg.sh label tl casefile env...
n=$1;tl=$2;f=$3;shift 3
r=$(env DBG=1 ROUTE_TL=$tl "$@" ./bk_cpu < ../../../bin/cf_local/cases/$f 2>&1 >/tmp/claude_dbg_$$ | tr '\n' ' ')
s=$(../../../bin/scorer ../../../bin/cf_local/cases/$f /tmp/claude_dbg_$$ | grep points); rm /tmp/claude_dbg_$$
echo "$n $(basename $f) | $r | $s"
