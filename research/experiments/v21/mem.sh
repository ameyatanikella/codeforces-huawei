set -e
while [ $(wc -l <full.csv) -lt 51 ];do sleep 2; done
for f in ../../tests/tests/cost_500.in ../research_v20/bench_shadow/sh_12_*.in;do
 for x in v20 v21;do python3 measure.py "$x" "$f";done
done >rss.log
cat rss.log|head -25
