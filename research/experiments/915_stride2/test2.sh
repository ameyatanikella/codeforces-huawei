set -e
E=research/experiments/915_stride2
for i in {1..60}; do
 if test $(wc -l <$E/paired.csv) -ge 151 && test $(wc -l <$E/reprice.csv) -ge 126;then
 PANEL=stride3915 python3 $E/run.py check 2.15 23 memo repeat rank miss
 exit
 fi
 sleep 3
done
