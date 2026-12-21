set -eu
D=research/experiments/relay
f=bin/cf_local/cases/s1217a/p23_s00_N497.in
/usr/bin/time -l bin/relay/release < "$f" >bin/relay/tested/default.out 2>$D/memory.log
bin/scorer "$f" bin/relay/tested/default.out
head -2 $D/memory.log
bash $D/verifygcc.sh >$D/gcc.log 2>&1
grep passed $D/gcc.log
