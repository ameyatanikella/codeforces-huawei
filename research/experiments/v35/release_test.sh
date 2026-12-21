#!/bin/bash
set -euo pipefail
cp rescore_b.log early_rescore.log
cp "$D/v35b.s" "$D/early.s"
bash margin.sh
# The second compile should differ only in the text of the default time.
sed 's/"4.75"/"4.60"/g' "$D/early.s" > "$D/retimed.s"
cmp "$D/retimed.s" "$D/v35b.s"
echo "Retimed assembly matches" | tee retime.log
bash capture.sh
