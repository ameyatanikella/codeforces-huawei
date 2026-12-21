set -eu
bash build.sh margins
export WORKERS=5 ONLY=study0
python3 - mcheck ledger .12 margins <<'PY'
from pathlib import Path
s=Path('viewrun.py').read_text().replace(">=180 for a",">=300 and r['file'].startswith('study2_') for a")
exec(s)
PY
