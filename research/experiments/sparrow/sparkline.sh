set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/fireline.py
bash "$D"/compile.sh fireline
controls='dunlin_min dunlin_min:r kagu_min kagu_min:r v36d v38_original v38_original:r'
SEED=5951557 PANEL=1,5,9,11,18,20,21,22,25 python3 "$D"/bench.py fireAudit @"$B"/sandpit 2 .68 $controls fireline:4097 fireline:4107 fireline:4353
SEED=6039222 python3 "$D"/bench.py fireStart @"$B"/runoff 2 1.72 $controls fireline:0 fireline:1 fireline:3 fireline:5 fireline:9 fireline:17 fireline:33 fireline:65 fireline:129 fireline:257 fireline:513 fireline:1025
python3 "$D"/both.py fireStart |tee "$D"/fireFirst.txt
