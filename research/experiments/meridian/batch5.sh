set -eu
D=research/experiments/meridian
python3 $D/bridge.py run & id=$!
python3 $D/third.py run & ix=$!
python3 $D/calibrate.py mr01
wait "$id"
wait "$ix"
python3 $D/audit.py bridgeAud order30256:0,open4972:1,tests:all,ex:all .38 0,1,6,23,31,51,75,127
python3 $D/audit.py surveyAud order30256:0,open4972:1,tests:all,ex:all .32 0,1,3,7,17,23,33,39
WORKERS=8 python3 $D/panel.py cutting1 order30256:0,open4972:1 2.0 6516823 bridge:0 bridge:3 bridge:6 bridge:17 bridge:35 bridge:67 survey:0 survey:3 survey:7 survey:17 survey:23 survey:33 survey:39 mr01 dunlin
