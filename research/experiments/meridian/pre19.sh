set -eu
D=research/experiments/meridian
for p in mr50 mr52 mr53; do
 python3 $D/release4.py "$p" >$D/build_$p.log 2>&1 &
done
wait
for p in mr50 mr52 mr53;do echo "$p";tail -4 $D/build_$p.log|cut -c1-112;done
python3 - <<'PY'
import sys
sys.path.insert(0,'research/experiments/meridian')
from cpu import cpumany,published
cpumany(published('mr36 mr37 mr41 mr42 mr50 mr52 mr53'.split()))
PY
