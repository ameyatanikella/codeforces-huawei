set -euo pipefail
source low_power_check.sh
export WORKERS=${WORKERS:-4}
bash build.sh rankcase
python3 casepost.py ranksanity vault1 .025 rankcase:RANKVERIFY=1:EXPONENT=2 rankcase:RANKVERIFY=1:EXPONENT=0
opts=(casepick:POLICY=2)
for k in IMPACT=0 IMPACT=.048 IMPACT=.11 IMPACT=-.048 IMPACT=.026:PRECENT=.67 IMPACT=.048:PRECENT=.52 IMPACT=.048:EXPONENT=2:PRADIUS=1.5 IMPACT=.025:EXPONENT=0 IMPACT=.003:EXPONENT=0 IMPACT=.003:LOCALPRIOR=1 IMPACT=.055:FEE=.071;do opts+=("rankcase:POLICY=2:$k");done
opts+=("rankcase:POLICY=6:IMPACT=.055")
python3 casepost.py rankgain vault1 .325 "${opts[@]}"
