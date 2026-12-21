set -eu
python3 gen.py dawn 367301287 8
count='posterior:FIT=7:COMBINE=.43:PUSH=.52'
small='posterior:FIT=1:RENEW=1:PUSH=.56:COMBINE=.53'
WORKERS=6 python3 benchb.py graphcheck2 1.956 dawn0,dawn1,dawn2,dawn3,dawn4,dawn5,dawn6,dawn7 adjusted "$count" "$small"
python3 stats.py graphcheck2.csv
python3 compact36.py graphcheck2
python3 rates2.py graphcheck2
for a in "$count" "$small";do for b in v36 adjusted v27b;do
 python3 paired36.py graphcheck2 "$a" "$b"
 python3 paired36.py graphcheck1,graphcheck2 "$a" "$b"
done;done
