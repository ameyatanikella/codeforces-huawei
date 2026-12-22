set -eu
D=research/experiments/meridian
B=bin/meridian
for arm in "$@"; do python3 $D/release2.py "$arm" >$D/"$arm".log 2>&1 & done
python3 $D/agenda.py build & a=$!
python3 $D/failure.py build & b=$!
wait "$a"
wait "$b"
wait
for arm in "$@";do tail -5 $D/"$arm".log;test -e versions/compact/"$arm".cpp;done
