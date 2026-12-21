set -eu
bash build.sh incomplete
b=MODEL=4:SMOOTH=.4:CORR=.26:MINF=.00001:STAY=2:AROUND=1
python3 degree_analysis.py geometry80 incomplete "incomplete:$b:MIX=0" "incomplete:$b:ROUND=2" "incomplete:$b:ROUND=4:DRAW=1" "incomplete:$b:ROUND=5:DRAW=2" "incomplete:$b:SPAN=185:SCATTER=.99:MIX=0" "incomplete:$b:SPAN=90:SCATTER=.97:MIX=0"
