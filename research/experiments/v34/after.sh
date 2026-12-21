set -euo pipefail
date
cp "$BINDIR/v34" ../../../bin/v34
bash validate.sh >validation.log 2>&1 || tail -8 validation.log
date
python3 verify.py >verified.log 2>&1 || tail -8 verified.log
date
python3 factorial.py >factor.log 2>&1 || tail -8 factor.log
date
