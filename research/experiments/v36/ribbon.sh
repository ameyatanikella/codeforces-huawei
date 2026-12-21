set -euo pipefail
bash build.sh weave
for group in short seeds; do
 python3 runpost.py braid_$group $group .70 weave:UPHILL=0 weave weave:BLOCK=1:WIDTH=35:RUN=4 weave:SHAPE=3:UPHILL=0 weave:START=.095:FINISH=.026:SUBSIDY=.8 weave:WIDTH=32:BLOCK=7:RUN=12:STALE=3000 weave:BLOCK=2:WIDTH=14:START=.055:FINISH=.02:STALE=25000
done
