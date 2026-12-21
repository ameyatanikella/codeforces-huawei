set -eu
# Optional diagnostics in this checkout, separate from the timed design below.
if [ -e vaultpost.csv ] && [ ! -e preflight18.log ];then
 bash next36.sh radius laminate wing >preflight18.log 2>&1
fi
bash build.sh growing
group=study0,study1,study2,wave0,wave1,wave2,trial0,trial1,trial2,kelp2,kelp5,kelp7
stress=world36442/block,world36442/ind,world36442/risk,world36442/mix,world36442/tight,axes36442/budget,axes36442/gain,axes36442/hazard,axes36442/roles,axes36442/ties
WORKERS=6 python3 designb.py dynamics1 1.821 "$group,$stress" 36957891
test "$(wc -l < dynamics1.csv)" -eq 7771
python3 contrasts.py dynamics1 > contrasts1.log
tail -8 contrasts1.log
