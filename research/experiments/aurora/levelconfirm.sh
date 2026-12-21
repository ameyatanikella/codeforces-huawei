set -eu
d=research/experiments/aurora
test "$(shasum -a 256 bin/stride/earlyroot.cpp|cut -d ' ' -f1)" = cdb84f06da1448a88b646d16978a5b3bf3db91059f94b5554200c8fef5ded8ea
python3 $d/lab.py gateonly aurora fix bill cap continuity fast sundial regret fork deep earlyonly
python3 $d/measure.py gateonly:bin/stride/gateonly.cpp
python3 $d/levelset.py
WORKERS=8 python3 $d/four.py leveltest levelfresh50 1.7 tip:forktip-cpu compass:compass-cpu early:earlyroot-cpu gate:gateonly-cpu context:rememberroot-cpu
python3 $d/paired_cpu.py level_evidence early/tip/leveltest:leveltest early/tip/roots:roots,leveltest:leveltest early/compass/leveltest:leveltest early/context/leveltest:leveltest early/gate/leveltest:leveltest gate/tip/leveltest:leveltest
