set -euo pipefail
unset ROUTE_TL ROUTE_RNG LOG
python3 instrument.py
for std in c++17 c++23;do g++ -std=$std -fsyntax-only compact.cpp;done
g++ -std=c++20 -DMOCK_WIN -fsyntax-only compact.cpp
sed -e '/^using namespace std/i\
#define _WIN32 1
' compact.cpp >"$BINDIR/checkwin.cpp"
g++ -std=c++20 -fms-extensions -fdeclspec -Wno-ignored-attributes -Wno-ignored-pragmas -fsyntax-only "$BINDIR/checkwin.cpp"
echo 'Syntax checks passed'
g++ -Wall -std=c++20 -O1 -march=native -fno-sanitize-recover=all -fsanitize=address,undefined compact.cpp -o "$BINDIR/sani"
g++ -Wall -std=c++20 -O1 -march=native -fno-sanitize-recover=all -fsanitize=address,undefined traced.cpp -o "$BINDIR/traced"
python3 sanitize.py
python3 oracle.py
/usr/bin/time -l "$BINDIR/v34" <../../tests/tests/cost_500.in >"$BINDIR/direct.out" 2> resource.log || {
 grep -q 'sysctl kern.clockrate: Operation not permitted' resource.log || exit 1
 echo 'Host blocked time -l memory reporting. Use wait4 RSS in run.py.'
}
"$BINDIR/score" ../../tests/tests/cost_500.in "$BINDIR/direct.out"
