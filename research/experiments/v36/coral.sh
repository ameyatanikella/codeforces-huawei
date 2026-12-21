set -eu
python3 gen.py coral 367943347 8
WORKERS=6 python3 benchb.py guardfresh 1.946 coral0,coral1,coral2,coral3,coral4,coral5,coral6,coral7 guardpacked
python3 stats.py guardfresh.csv
for b in v27b v36 v20;do python3 paired36.py guardfresh guardpacked "$b";done
BINDIR="$D" python3 ../v27/shift.py 36719 8
BINDIR="$D" python3 ../v27/axes.py 36719 6
stress=world36719/block,world36719/ind,world36719/risk,world36719/mix,world36719/tight,axes36719/budget,axes36719/gain,axes36719/hazard,axes36719/roles,axes36719/ties
WORKERS=6 python3 benchb.py coraledge 1.946 "$stress" guardpacked
python3 stats.py coraledge.csv
for b in v27b v36 v20;do python3 paired36.py coraledge guardpacked "$b";done
python3 verifyruns.py guardfresh coraledge,36719 graphredo graphcheck1 graphcheck2 > proofb.log
STRICT=0 python3 verifyruns.py graphfull >> proofb.log
bash guardcheck.sh > guardcheck.log 2>&1
