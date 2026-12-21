set -eu
bash build.sh cabinet casebase casepick casetime
python3 gen.py yarrow 368410757 6
export WORKERS=6
python3 collectlive.py vault1 1.926 yarrow0,yarrow1,yarrow2,yarrow3,yarrow4,yarrow5
python3 stats.py vault1.csv
python3 verifyruns.py vault1
base=MODEL=4:SMOOTH=.4:CORR=.26
rich=$base:MINF=.00001:STAY=2:AROUND=1
python3 casepost.py vaultpost vault1 .333 casepick:POLICY=0 casepick casepick:POLICY=2 casepick:POLICY=14 casepick:MINF=.00001:STAY=2:AROUND=1 "casetime:$base:MIX=0" "casetime:$rich:MIX=0" "casetime:$rich:ROUND=1" "casetime:$rich:ROUND=4:DRAW=1" "casetime:$rich:ROUND=2:COUPLE=1.25" casetime:MODEL=7:SMOOTH=.31:POLICY=14:WIDTH=175:SPAN=130:CAP=7:MIX=0
