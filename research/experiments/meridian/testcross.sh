set -eu
D=research/experiments/meridian
python3 $D/crossing.py compile
python3 $D/audit.py crossAud canyon:0,lagoon:0,tests:all,tests_hard:all,ex:all .29 0,1,2,3,4,5,6,7
python3 $D/design.py dag:2573:3 open:4972:2 links:36301:3
WORKERS=8 python3 $D/panel.py crossing1 dag2573:0,links36301:0 2.0 4383248 cross:0 cross:1 cross:3 cross:7 dunlin
