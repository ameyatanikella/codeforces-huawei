set -eu
bash build.sh policy
WORKERS=7 python3 design.py grid1 1.25 study0,study1,study2,world36251/ind,world36251/risk,world36251/block,world36251/tight,world36251/mix,axes36251/budget,axes36251/ties,axes36251/gain,axes36251/hazard,axes36251/roles 7 3622957 >grid1.log 2>&1
