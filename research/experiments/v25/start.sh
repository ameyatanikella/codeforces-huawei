set -eu
bash setup.sh
for std in 20 23;do
 g++ -O3 -march=native -std=c++"$std" -Wall -S ../../../versions/compact/v24.cpp -o "$BINDIR/std$std.s"
done
cmp "$BINDIR/std20.s" "$BINDIR/std23.s" && echo "v24 C++20 and C++23 identical local assembly" || diff -u "$BINDIR/std20.s" "$BINDIR/std23.s"|head -14
g++ --version
