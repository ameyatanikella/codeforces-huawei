set -eu
python3 gen.py kelp 366501139 8
main='posterior:FIT=2:PUSH=0:USED=0:COMBINE=.5'
count='posterior:FIT=7:COMBINE=.43:PUSH=.52'
small='posterior:FIT=1:RENEW=1:PUSH=.56:COMBINE=.53'
WORKERS=6 python3 benchb.py graphcheck1 1.947 kelp0,kelp1,kelp2,kelp3,kelp4,kelp5,kelp6,kelp7 adjusted "$main" "$count" "$small"
python3 stats.py graphcheck1.csv
python3 rates2.py graphcheck1
python3 compact36.py graphcheck1
python3 meters.py graphcheck1 DISTR
for b in v27b v36 adjusted;do python3 paired36.py graphcheck1 "$main" "$b"; done
