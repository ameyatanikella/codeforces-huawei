set -eu
d=research/experiments/aurora
test "$(shasum -a 256 bin/stride/capstan2.cpp|cut -d ' ' -f1)" = a01c7837d3efe544942a03f8353327ef4bb4d44df7facb3a056b3e30042c07e3
python3 $d/independent.py
WORKERS=9 python3 $d/four.py prospect prospect50 1.7 summit:summit-cpu repeat:summit-cpu waypoint:waypoint2-cpu meridian:meridian-cpu capstan:capstan2-cpu v38:v38_original-cpu v36d:v36d-cpu
python3 $d/paired_cpu.py prospect_evidence capstan/waypoint/prospect:prospect capstan/meridian/prospect:prospect capstan/summit+repeat/prospect:prospect capstan/waypoint/returnA:returnA,returnB:returnB,prospect:prospect
