set -e
E=research/experiments/915_stride2
for i in {1..60};do
 if test -x $E/blend && test -x $E/focus && test $(wc -l <$E/confirm.csv) -ge 201; then
 python3 $E/run.py learn 1.65 3 memo repeat miss focus blend rank
 exit
 fi
 sleep 2
done
