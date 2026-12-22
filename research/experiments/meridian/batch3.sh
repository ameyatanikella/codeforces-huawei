set -eu
D=research/experiments/meridian
python3 $D/pricing.py build & id=$!
if [ ! -f versions/compact/mr01.cpp ]; then python3 $D/publish.py mr01; fi
wait "$id"
python3 $D/audit.py pricing dag2573:2,links36301:2,tests:all,ex:all .25 0,1,7,12,70,135,205,255
WORKERS=8 python3 $D/panel.py price1 open4972:0,links36301:2,dag2573:2 2.0 74369577 pricing:0 pricing:1 pricing:7 pricing:12 pricing:70 pricing:135 pricing:205 pricing:255 mr01 dunlin
