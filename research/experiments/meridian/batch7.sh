set -eu
D=research/experiments/meridian
export WORKERS=5
python3 $D/refresh.py ports1 > $D/refresh6.log
if [ ! -f versions/compact/mr03.cpp ]; then python3 $D/prepare.py mr03; fi
python3 $D/cpu.py build
python3 $D/audit.py gapAud mix72913:1,dag4147:2,tests:all,ex:all .37 0,1,2,3,4,6,8,12,17,35,57
python3 $D/audit.py vacAud mix72913:1,dag4147:2,tests:all,ex:all .41 0,1,2,3,4,5,6,8,12,17,35,57,68,119,351
python3 $D/vac_count.py mix72913:1 352 > $D/vactest.tsv
CLOCKED=1 python3 $D/panel.py vac1 mix72913:0,order30256:1 2.0 76831555 gapval:0 gapval:1 gapval:2 gapval:3 gapval:4 gapval:12 gapval:17 gapval:35 vacancy:0 vacancy:1 vacancy:2 vacancy:4 vacancy:23 vacancy:42 vacancy:100 vacancy:308 mr01 mr02 mr03 pricing:0 dunlin
