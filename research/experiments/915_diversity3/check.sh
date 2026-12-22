set -e
E=research/experiments/915_diversity3
for i in {1..60}; do
 if test $(wc -l <$E/niche.csv) -ge 176 && test $(wc -l <$E/bands.csv) -ge 126;then
 PANEL=diversity4915 python3 $E/run.py check 2.15 12 memo repeat crowd shelves
 exit
 fi
 sleep 3
done
