#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
source low_power_check.sh
export WORKERS=${WORKERS:-4}
if [ ! -e cfstat/confirmations/freshc.json ];then python3 confirmation.py freshc --freeze blue2;fi
python3 confirmation.py freshc --run
tags=$(python3 -c "import json;print(','.join(x['tag'] for x in json.load(open('cfstat/confirmations/freshc.json'))['panels']))")
bash reports36c.sh --core --extra "fresh:blue2:$tags" short:blue2:freshclimit repeat:blue2:freshcshh
cd ../cf_local
python3 residual_readout.py "fresh=$tags" --name confirmation
python3 validate_report.py
