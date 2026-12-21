set -e
d=research/experiments/pelagic
bash "$d/bonds_set.sh" || echo "inspect bonds build logs"
for v in weavex loomx shuttlex; do bash $d/thread.sh $v >bin/$v/build.log 2>&1 & done
wait
for v in weavex loomx shuttlex; do head -c 420 bin/$v/build.log; test -x bin/$v/$v || exit 1; done
python3 $d/helix.py weavex 2 loomx shuttlex crosswind undertow >$d/thread.csv
