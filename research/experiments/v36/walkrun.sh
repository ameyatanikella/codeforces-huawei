set -euo pipefail
bash build.sh walk
python3 runpost.py walk1 seeds .45 walk walk:MAXCHECK=1 walk:MAXCHECK=2:PRICE=0.65 walk:TTL=1:RANDP=.12:SPACE=.18 walk:MAXCHECK=1:TTL=4:SPACE=.1:PRICE=.55:SIZE=4 walk:MAXCHECK=3:TTL=2:SPACE=.08:PRICE=0:RANDP=.033
python3 runpost.py walk2 short .55 walk walk:MAXCHECK=1 walk:MAXCHECK=2:PRICE=0.65 walk:TTL=1:RANDP=.12:SPACE=.18 walk:MAXCHECK=1:TTL=4:SPACE=.1:PRICE=.55:SIZE=4 walk:MAXCHECK=3:TTL=2:SPACE=.08:PRICE=0:RANDP=.033
