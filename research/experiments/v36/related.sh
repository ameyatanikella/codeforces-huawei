#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
source low_power_check.sh
bash build.sh related_mentor check_related
"$D/check_related"
python3 mentorrun.py related116 related_mentor ordinary:MODEL=0 ref:REWARD=0 balanced main:REWARD=1 weak:TARIFF=.08 strong:TARIFF=.47 finite:PASSES=0:REWARD=1 local:DRIFT=1 tight:DEGREE=.066 broad:DEGREE=.28 many:CONTACTS=19 uniform:TRUST=0 dense:MODEL=0:CAP=8:DEG=23:SPAN=156:SCATTER=1 denseb:CAP=8:DEG=23:SPAN=156:SCATTER=1
python3 related_read.py
