set -eu
export BINDIR=/tmp/ic27
bash setup.sh
g++ --version
for std in 17 20 23; do
 g++ -S -std=c++$std -O3 -march=native ../../../versions/compact/v26b.cpp -o $BINDIR/std$std.s
 sed -E 's/;.*$//;s/[[:space:]]+$//' $BINDIR/std$std.s >$BINDIR/std$std.body
done
shasum -a 256 $BINDIR/std*.body
