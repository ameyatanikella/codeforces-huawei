set -e
while [ $(wc -l <r6.csv) -lt 365 ];do sleep 2;done
LOG=1 sh run.sh r7 1.5 v20,lab:MODE=3:FQ=8,lab:MODE=2:FQ=11:EXT=1,lab:MODE=2:FQ=10,lab:MODE=0:FQ=13,lab:MODE=0:FQ=0 8
