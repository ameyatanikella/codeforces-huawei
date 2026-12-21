set -eu
d=research/experiments/aurora
python3 $d/tempo.py
python3 $d/four.py corethird levelfresh50 1.7 cove:coveshared-cpu tempo:temposhared-cpu
python3 $d/four.py corehalf tidal50 1.7 cove:covehalf-cpu tempo:tempohalf-cpu
python3 $d/paired_cpu.py tempo_evidence tempo/cove/corethird:corethird tempo/cove/corehalf:corehalf
