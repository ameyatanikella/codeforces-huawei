#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
app=../../tools/cf_local.py
source allow_failed.sh
D="${CF_LOCAL_DIR:-$(cd ../../.. && pwd)/bin/cf_local}"
for spec in native:23 x64:20 x64:23;do
 arch=${spec%:*}
 std=${spec#*:}
 python3 check_harness.py "$arch" "$std" > "$arch$std-QA.log" 2>&1
 python3 "$app" probe --engine "$arch" --std "$std" --reps 3
 local_panel v36 v36b --tag "smoke$arch$std" --inputs "$D/cases/smoke" --share sample --engine "$arch" --std "$std" --workers 3
 python3 "$app" verify "smoke$arch$std" --workers 3
done
