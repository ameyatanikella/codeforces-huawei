set -eu
b=${1:-vstar}
CXX=${CXX:-g++}
flags=(-DTESTING36)
if grep -q 'static Data data0' "$D/$b.cpp";then flags+=(-DPACKED_FIELDS);fi
if grep -q 'source-indexed last edge' "$D/$b.cpp";then flags+=(-DONLY_SEEN);fi
if grep -q 'int prev\[M\],by\[M\]' "$D/$b.cpp";then flags+=(-DONLY_SEEN);fi
"$CXX" -O2 -march=native -std=c++20 -Wall -DSOLVER="\"$D/$b.cpp\"" "${flags[@]}" audit36.cpp -o "$D/check36"
"$D/check36"
if [ "${2:-}" = "asan" ];then
 "$CXX" -O1 -std=c++20 -g -Wall -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=all -DSOLVER="\"$D/$b.cpp\"" "${flags[@]}" audit36.cpp -o "$D/asan36"
 "$D/asan36"
fi
