set -eu
bash build.sh orbit
python3 gen.py probe 362738119 3
WORKERS=5 BINDIR="$D" python3 ../v27/shift.py 36442 8
WORKERS=5 BINDIR="$D" python3 ../v27/axes.py 36442 6
WORKERS=6 python3 orbitdesign.py grid2 1.48 probe0,probe1,probe2,world36442/ind,world36442/risk,world36442/block,world36442/tight,world36442/mix,axes36442/budget,axes36442/ties,axes36442/gain,axes36442/hazard,axes36442/roles 6 36251387 >grid2.log 2>&1
python3 rate.py grid2
python3 dock.py grid2
python3 orbitsurface.py grid2 >orbitsurface.log
python3 orbitreg.py grid2 >orbitreg.log
