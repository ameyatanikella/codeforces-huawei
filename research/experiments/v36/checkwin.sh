set -eu
n=${1:-v36}
# Force only the solver timer branch, leaving host C++ headers set up for the host.
sed 's/_WIN32/ROUTE_TARGET_WIN/g' "$D/$n.cpp" >"$D/$n.win.cpp"
g++ -O3 -std=c++20 -Wall -fsyntax-only -DROUTE_TARGET_WIN -fdeclspec -fms-extensions -Wno-ignored-attributes "$D/$n.win.cpp"
