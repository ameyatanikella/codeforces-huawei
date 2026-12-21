set -eu
bash build.sh residual
export WORKERS=6
python3 viewrun.py fund1 ledger .316 post36base preferences residual residual:CREDIT=1:CLIP=10:LINKS=0 residual:CREDIT=.66:LINKS=0:CLIP=.5 residual:CREDIT=-.54:LINKS=0 residual:CREDIT=.49:LINKS=.37 residual:CREDIT=0:LINKS=.22 residual:CREDIT=0:LINKS=-.32 residual:CREDIT=.88:LINKS=-.25:BOUND=0 residual:CREDIT=.16:LINKS=.05:WIDTH=430:CLIP=1.7 residual:CREDIT=.98:LINKS=-.09:WIDTH=175:CLIP=.23
test "$(wc -l < fund1.csv)" -eq 1056
