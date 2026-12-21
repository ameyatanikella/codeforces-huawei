set -eu
D=research/experiments/meridian
B=bin/meridian
export WORKERS=${WORKERS:-6} CLOCKED=1
python3 $D/gate.py python3 $D/arena.py high:611413:3 loose:41137:3 tight:59133:2 flat:64031:2 shared:32567:2
python3 $D/panel.py branch1 high611413:0,loose41137:0 2.0 11495417 dunlin apexr1a north1 mr07 pricing:0 direct:9 direct:512 race:0 race:1 race:2 race:4 race:8 race:16 race:32 race:128 race:256 race:512 race:1024 race:2048 raceN:0 raceN:256 raceN:4096 splice:0 splice:1 splice:8 splice:32 splice:128 splice:133 splice:256 spliceN:0 spliceN:128 imprint:0 imprint:16 imprint:128 imprint:256 imprint:512 imprint:1024 imprint:2048 imprintN:0 imprintN:2048
