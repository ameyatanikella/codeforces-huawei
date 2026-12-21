set -eu
D=research/experiments/oriel915
B=bin/oriel915
python3 $D/guide.py & a=$!
python3 $D/tri.py & b=$!
python3 $D/debt.py & c=$!
wait $a
wait $b
wait $c
python3 $D/bench.py debtcheck 'dag2573:0' .3 debt:15
python3 $D/bench.py structure1 'flat64031:0,traits80315:0,dag65037:0,tight671293:0' 1.04 kagu lean lean:r tri:1 tri:3 tri:4 'tri:3+REACH=1+TOP=2+NEXT=24' debt:0 debt:3 debt:7 'debt:7+FEE=.04' guide:0 guide:1 guide:2 guide:4 'guide:1+COST=-.045' 'guide:5+COST=-.08' 'guide:3+COST=.065'
python3 $D/paired.py structure1 lean,lean:r
