set -eu
d=research/experiments/landfall
python3 $d/confluence.py
python3 $d/measure.py estuary:bin/stride/estuary.cpp
bash $d/finalize.sh estuary
python3 $d/sealgen.py coast100 860241931107
cp bin/stride/coast100/manifest.json $d/coast100.json
sed 's/91711,160823,425699,931423/53431,267851,510817,836357/' $d/sealbench.py >$d/mixedbench.py
python3 $d/mixedbench.py coast_AB coast100 1.7 tempo:temporelease-cpu eddy:eddyfinal-cpu estuary:estuaryfinal-cpu
sed -e 's/sealbench/mixedbench/g' -e 's/bay/coast/g' -e "s/'tidal'/'estuary'/g" $d/sealread.py >$d/coast_stats.py
python3 $d/coast_stats.py
python3 $d/audit.py coast_AB
python3 $d/valid.py
