set -eu
d=research/experiments/tidepool
python3 $d/archive.py
python3 $d/measure.py cordage:bin/stride/cordage.cpp bowsprit:bin/stride/bowsprit.cpp
python3 research/experiments/aurora/robustset.py sound50 590284853
cp bin/stride/sound50/manifest.json $d/sound50.json
python3 $d/four.py extension sound50 1.7 eddy:eddyfinal-cpu tempo:temporelease-cpu hawser:hawserfinal-cpu cordage:cordage-cpu bowsprit:bowsprit-cpu
python3 $d/paired_cpu.py extensions $(for a in cordage bowsprit hawser;do for r in eddy tempo hawser;do if [ "$a" != "$r" ];then echo "$a/$r/extension:extension";fi;done;done)
python3 $d/audit.py extension
