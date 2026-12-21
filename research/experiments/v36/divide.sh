set -eu
bash build.sh divide
for p in seeds short; do
 WORKERS=4 python3 runpost.py split_${p} $p .49 divide divide:K=1:PAD=2 divide:K=2:SPAN=20:PAD=3 divide:K=6:SPAN=30:EDGE=1 divide:K=8:SPAN=60:PAD=14:ATTEMPTS=20 divide:TYPE=1:K=2:SPAN=26:ATTEMPTS=9 divide:K=12:SPAN=26:LOOK=.86:SPREAD=.045
done
