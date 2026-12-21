set -eu
bash build.sh laminate4 laminate8 laminateOracle laminateCheck
export WORKERS=6
base=MODEL=4:SMOOTH=.4:CORR=.26:MINF=.00001:STAY=2:AROUND=1:MIX=0
arms=()
for setting in SPAN=112 SPAN=202 SPAN=250:CAP=9:DEG=23 SPAN=170:CAP=7:WIDTH=154 SPAN=112:SPLIT=1 SPAN=112:SPLIT=2 SPAN=112:SPLIT=3 SPAN=112:SPLIT=5 SPAN=108:SPLIT=4:EXTRA=72 SPAN=112:SPLIT=1:ROUND=0:CAP=7:WIDTH=108;do arms+=("laminate4:$base:$setting");done
for setting in SPAN=500:SCATTER=0:CAP=8 SPAN=144:SPLIT=3:EXTRA=500:CAP=8 SPAN=244:SPLIT=1:WIDTH=90;do arms+=("laminate8:$base:$setting");done
# Geometry uses the larger representation. The four-word time runs cap at 254.
python3 mentorrun.py deepzones laminateOracle "${arms[@]}"
python3 casepost.py deepverify vault1 .039 laminateCheck:$base:SPAN=420:SPLIT=3:EXTRA=500
python3 casepost.py deepgain vault1 .335 "casetime:$base" "${arms[@]}"
