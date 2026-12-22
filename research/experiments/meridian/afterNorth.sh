set -eu
D=research/experiments/meridian
B=bin/meridian
python3 $D/prepare_north.py mr14 >$D/mr14.log 2>&1 & u=$!
python3 $D/quorum.py build >$D/quorum.log 2>&1 & x=$!
python3 $D/joinlive.py build >$D/joinlog.txt 2>&1 & y=$!
python3 $D/direct.py build >$D/directlog.txt 2>&1
wait "$x"
wait "$y"
wait "$u"
wc -lc versions/compact/mr14.cpp
