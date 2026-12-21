set -eu
d=research/experiments/landfall
sed -e "s/generate(z,seed,2,/generate(z,seed,4,/" research/experiments/aurora/robustset.py >$d/sealgen.py
sed 's/12345,87643,236639,731509/91711,160823,425699,931423/' $d/four.py >$d/sealbench.py
python3 $d/sealgen.py bay100 710423180913
cp bin/stride/bay100/manifest.json $d/bay100.json
python3 $d/sealbench.py bay_AB bay100 2.0 tempo:temporelease-cpu eddy:eddyfinal-cpu tidal:tidalfinal-cpu
python3 $d/audit.py bay_AB
python3 $d/valid.py
python3 $d/sealread.py
