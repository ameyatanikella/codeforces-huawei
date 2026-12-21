set -eu
D=research/experiments/meridian
for name in mr29 mr27 mr30;do
 python3 $D/release2.py "$name" >$D/"$name".log 2>&1 &
done
wait
for name in mr29 mr27 mr30;do
 tail -8 $D/"$name".log
done
