#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
source ../v36/low_power_check.sh
shasum -a 256 -c locked_methods.sha256
shasum -a 256 -c matched_methods.sha256
export WORKERS=${WORKERS:-4}
bash alternative_matched.sh fit decision >alternative.log 2>&1
python3 check_fit.py --alternative >recheck.log 2>&1
python3 publish.py
bash alternative_matched.sh audit >altaudit.log 2>&1
python3 stability.py mix01 mix02 archive01 archive02 mix03 repeat03 tune04 refine reviewlock reviewprior reviewlegacy auditupdated1 auditupdated2 auditlegacy1 auditlegacy2 auditoldlaw1 auditoldlaw2 auditprior1 auditprior2 --training
