set -eu
D=research/experiments/meridian
python3 $D/release9.py mr101 >$D/ready101.log 2>&1 & a=$!
python3 $D/release9.py mr102 >$D/ready102.log 2>&1 & b=$!
python3 $D/release9.py mr104 >$D/ready104.log 2>&1 & c=$!
r=0
wait $a || r=1
wait $b || r=1
wait $c || r=1
tail -n 3 $D/ready10{1,2,4}.log
exit $r
