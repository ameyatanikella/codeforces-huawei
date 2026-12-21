set -eu
D=research/experiments/meridian
export WORKERS=6 CLOCKED=1
python3 $D/stress.py traits:36411:3 spread:65317:3 budget:23481:2
python3 $D/audit.py sprAud dag4147:2,wide38681:2,tests:all,ex:all .35 0,1,3,7,21,33,85,127,128,190,349,560,1029,1561
python3 $D/audit.py ringAud dag4147:2,wide38681:2,tests:all,ex:all .37 0,1,3,7,8,9,11,17,26,33,71,91,129,243,354,511
python3 $D/ringCount.py ringAud traits36411:2 89 > $D/ringCount.tsv
python3 $D/panel.py sprout1 traits36411:0,spread65317:0 2.0 723510 sprout:0 sprout:1 sprout:2 sprout:4 sprout:8 sprout:16 sprout:32 sprout:48 sprout:65 sprout:68 sprout:128 sprout:136 sprout:256 sprout:512 sprout:1024 sprout:1036 focus:129 mr07 mr09 mr01 dunlin pricing:0 ring:0 ring:1 ring:10 ring:89 ring:320 ring:403
