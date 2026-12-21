set -eu
D=research/experiments/meridian
export WORKERS=7 CLOCKED=1
python3 $D/forge12.py build
python3 $D/arena.py high:611413:3 loose:41137:3 tight:59133:2 flat:64031:2 shared:32567:2
python3 $D/audit.py arrivalAud budget23481:1,high611413:0,loose41137:1,tests:all,ex:all .38 0,1,2,4,8,17,33,136,141,271,381,412,510
python3 $D/audit.py rallyAud budget23481:1,high611413:0,loose41137:1,tests:all,ex:all .36 0,1,2,4,8,17,33,136,141,271,381,412,510
python3 $D/panel.py rally1 high611413:0,loose41137:0 2.0 81726361 rally:0 rally:1 rally:2 rally:4 rally:8 rally:16 rally:32 rally:40 rally:64 rally:128 rally:256 rally:261 arrival:0 arrival:2 arrival:4 arrival:8 arrival:16 arrival:34 arrival:73 arrival:128 arrival:141 arrival:160 arrival:400 mr01 mr07 mr09 dunlin combo7 pricing:0
