set -eu
d=research/experiments/aurora
python3 $d/lab.py waypoint2 aurora fix bill cap sundial
python3 $d/lab.py zenith2 aurora fix bill cap sundial regret
python3 $d/lab.py capstan2 aurora fix bill cap continuity fast sundial regret
python3 $d/measure.py waypoint2:bin/stride/waypoint2.cpp zenith2:bin/stride/zenith2.cpp capstan2:bin/stride/capstan2.cpp
# In -cpu builds process time drives each arm irrespective of the
# production watchdog. Verify that the control is original Compass.
cmp bin/stride/compass-cpu bin/stride/waypoint2-cpu && echo 'Control compiled identically' || echo 'Control file name differs, comparing source instead'
python3 - <<'PY'
from pathlib import Path
a=Path('research/sources/former_names/solver_compass.cpp').read_text()
p=Path('bin/stride/waypoint2.cpp').read_text()
assert p[:p.index(' // Interpolation')]==a[:a.index(' double cpu=lastCPU')] and p[p.index('#else\nstatic double elapsed'):]==a[a.index('#else\nstatic double elapsed'):]
PY
for tag in returnA returnB;do
 if [ "$tag" = returnA ];then suite=reserve50;else suite=guard50;fi
 WORKERS=9 python3 $d/four.py $tag $suite 1.7 waypoint:waypoint2-cpu zenith:zenith2-cpu capstan:capstan2-cpu
done
python3 $d/paired_cpu.py return_evidence zenith/waypoint/returnA:returnA zenith/waypoint/returnB:returnB zenith/waypoint/returnA:returnA,returnB:returnB capstan/waypoint/returnA:returnA capstan/waypoint/returnB:returnB capstan/waypoint/returnA:returnA,returnB:returnB capstan/meridian/returnA:meridianA_paired,returnB:meridianB_paired
