set -eu
test "$(wc -lc < "versions/compact/$1.cpp" | awk '{print $1+$2}')" -lt 65537
docker run --rm --network none --platform linux/amd64 -i 82549aa8f90a sh -ec 'cat >/tmp/s.cpp; g++ -dumpfullversion; g++ -std=gnu++23 -O2 -DONLINE_JUDGE -static /tmp/s.cpp -o /tmp/solver; printf "3 1 302\n1 100 1 1\n1 0 100 1\n1 0 100 1\n0 0 0 0 0 0 0 0 0\n0 0 0 0 0 0 0 0 0\n0\n1 3\n1 3\n1 3\n"| /tmp/solver' <"versions/compact/$1.cpp"
