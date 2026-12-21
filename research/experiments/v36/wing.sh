set -eu
bash build.sh wing wingCheck
export WORKERS=6
base=MODEL=4:SMOOTH=.4:CORR=.26:MINF=.00001:STAY=2:AROUND=1:MIX=0
arms=()
for setting in ENTRY=0:PARTIAL=0 ENTRY=0 ENTRY=1 ENTRY=1:OPEN=.11 ENTRY=2 ENTRY=3 ENTRY=4:WIDTH=112 BREAK=1 BREAK=2 BREAK=3 BREAK=3:WIDTH=140:SPAN=75:CAP=7 BREAK=4:WIDTH=103:SPAN=55 BREAK=3:OPEN=.089:NEAR=.021 BREAK=3:OPEN=.06:LEAN=.0025 BREAK=3:WIDTH=95:CAP=8:SPAN=182;do arms+=("wing:$base:$setting");done
python3 casepost.py wingverify vault1 .057 wingCheck:$base:BREAK=4:ENTRY=4:CAP=8 wingCheck:$base:BREAK=1:SPAN=255
python3 casepost.py winggain vault1 .332 "casetime:$base" "${arms[@]}"
