set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/stow_math.py
python3 "$D"/stow.py
python3 "$D"/stow_recover.py
bash "$D"/compile.sh stow stowTest stowDeep
REF=bondC GROUP="$B"/canyon ARM=dunlin_min python3 "$D"/probe.py stowOldC stowTest .14 65536 65537 65538 65540 65544 65552 65568 65570 65578 65600 65602 65596
REF=bondL GROUP="$B"/lagoon ARM=dunlin_min python3 "$D"/probe.py stowOldL stowTest .14 65536 65537 65538 65540 65544 65552 65568 65570 65578 65600 65602 65596
python3 "$D"/stow_results.py stowOldC stowOldL

SEED=6313219 python3 "$D"/bench.py stowRepair @"$B"/lagoon 0 .79 dunlin_min dunlin_min:r spinnaker v38_original v38_original:r v36d stowDeep:82432 stowDeep:82433 stowDeep:82434 stowDeep:115200 stowDeep:213504 stowDeep:344576 stowDeep:606720 stowDeep:1131008
python3 "$D"/stow_deep_results.py stowRepair
