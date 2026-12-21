D=research/experiments/oriel915
B=bin/oriel915
if test -x $B/parcels && test -x $B/splice; then
 if python3 $D/verify.py parcels splice cruise retrace scent >$D/sanitize.log 2>&1;then
 FILTER=1,4,5,8,13,16,19,22,25 python3 $D/bench.py guard2 's1217a:2,flat19413:1,tight59133:0,dag65037:1,budget23481:1' .48 'parcelscheck:11+PORT=.75+KEEP=.72+FROM=.07+SPAN=.029' 'splicecheck:22+HZ=66' 'splicecheck:29+HZ=84' cruisecheck retracecheck:63 scentcheck:127 >$D/guard2.log 2>&1
 grep -E 'Done|INVALID' $D/guard2.log|head -5
 else tail -8 $D/sanitize.log;fi
fi
