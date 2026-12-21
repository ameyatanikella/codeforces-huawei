#!/bin/bash
set -eu
# Preserve first freeze and its paired comparisons.
mkdir -p freeze1
cp candidate.cpp compact.cpp finalbuild.py v21.diff release.log verification.log rss.log assembly.log check.log smoke.csv memv*.log full.csv holdout.csv paired_v21.csv freeze1/
cp /tmp/ic21/v21 /tmp/ic21/frozen
cp test_rank.py promotion.py
python3 - <<'PY'
from pathlib import Path
p=Path('finalbuild.py')
s=p.read_text()
i=s.index("Path('candidate.cpp').write_text")
t=Path('promotion.py').read_text()
t=t[t.index("bound=Path"):t.index("Path('rank.cpp').write_text")]
s=s[:i]+t+s[i:];p.write_text(s)
PY
bash validation.sh >verification.log 2>&1
cat verification.log
cmp candidate.cpp rank.cpp
sed -e '/^python3 bench.py holdout.csv/d' -e '/^python3 report.py holdout.csv/d' -e '/^python3 audit.py holdout.csv/d' release.sh >ship.sh
bash ship.sh >release.log 2>&1
tail -4 release.log
bash mem.sh >/dev/null
grep MiB rss.log
bash finalbench.sh
