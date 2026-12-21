set -e
pids=()
B=bin/sparrow
for v in "$@"; do
 g++-16 -O3 -march=native -std=c++23 "$B/$v.cpp" -o "$B/$v" >"$B/$v.build" 2>&1 &
 pids+=("$!")
done
status=0
for process in "${pids[@]}"; do wait "$process" || status=1; done
if [ "$status" != 0 ]; then
 for v in "$@"; do grep -m 4 "error:" "$B/$v.build" |cut -c1-185 || true; done
 exit 1
fi
for v in "$@"; do
 head -15 "$B/$v.build"
 test -x "$B/$v" || exit 1
done
# Trigger first execution checks before the measured sweep starts.
for v in "$@"; do
 ROUTE_TL=.08 "$B/$v" < research/tests/ex/ex1.in > "$B/$v.warm" 2> "$B/$v.warmlog"
 bin/scorer research/tests/ex/ex1.in "$B/$v.warm" >/dev/null
done
