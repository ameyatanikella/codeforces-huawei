set -eu
D=research/experiments/oriel915
python3 $D/temper.py & a=$!
python3 $D/credit.py & b=$!
wait $a;wait $b
python3 $D/bench.py policy1 'flat19413:1,traits80315:2,dag4147:2,loose31973:0,tight59133:1' 1.93 kagu dunlin lean credit:9 credit:10 credit:11 'credit:1+MIX=.5+BIAS=.25' 'credit:2+PICK=.8' 'credit:3+PICK=.4+MIX=.36' temper:1 'temper:1+LOW=.46+AT=.66' temper:4 'temper:7+SPAN=18' 'temper:9+EFF=1.6'
python3 $D/compare.py policy1
