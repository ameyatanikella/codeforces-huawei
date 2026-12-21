set -eu
D=research/experiments/meridian
python3 $D/short.py compile & id=$!
python3 $D/dualend.py compile
wait "$id"
python3 $D/audit.py shortAud dag2573:2,links36301:1,tests:all,ex:all .33 0,1,2,3,4,5,6,7
WORKERS=8 python3 $D/panel.py short1 dag2573:1,links36301:1 2.0 7811931 shortD:0 shortD:1 shortD:3 shortD:6 dualend:0 dualend:3 dunlin
