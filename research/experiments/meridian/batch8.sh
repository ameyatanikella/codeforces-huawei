set -eu
D=research/experiments/meridian
python3 $D/fused.py run & t=$!
python3 $D/velocity.py compile & c=$!
python3 $D/flexible.py run & a=$!
python3 $D/pulse.py run
wait "$t"
wait "$c"
wait "$a"
python3 $D/audit.py flexAud dag4147:2,wide38681:2,tests:all,ex:all .38 0,1,2,4,14,21,33,50,73,83,190,320,511
python3 $D/audit.py pulseAud dag4147:2,wide38681:2,tests:all,ex:all .35 0,1,3,7,9,11,17,26,33,71,91
python3 $D/audit.py focusAud dag4147:2,wide38681:2,tests:all,ex:all .35 0,1,2,4,6,7,8,9,13,20,32,71,128,557,1029
python3 $D/velocity.py samples
python3 $D/velocity.py velocity1
