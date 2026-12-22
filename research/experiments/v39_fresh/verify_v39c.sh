#!/usr/bin/env bash
set -e

echo "=== 1. CRLF Size & Baseline Integrity ==="
python3 - <<'EOF'
s = open("versions/compact/v39c.cpp").read()
assert "\r" not in s
lf = len(s.encode()); nl = s.count("\n"); crlf = lf + nl
print(f"versions/compact/v39c.cpp: {nl} lines, {lf} LF B, {crlf} CRLF B (headroom {65536 - crlf} B)")
assert crlf <= 65536
EOF
shasum -a 256 versions/compact/v38_original.cpp research/sources/former_names/solver_v38_original.cpp versions/compact/v39c.cpp

echo "=== 2. Build worst-case synthetic N=500 maxC=26 stress test ==="
python3 - <<'EOF'
toks = open("bin/cf_local/cases/s1217a/p13_s00_N497.in").read().split()
it = iter(toks)
N = int(next(it)); L0 = next(it); B = next(it)
agents = [(next(it), next(it), next(it), next(it)) for _ in range(N)]
S = [next(it) for _ in range(N*N)]
R = [next(it) for _ in range(N*N)]
M = int(next(it))
edges = [(next(it), next(it)) for _ in range(M)]
# Make every agent i have window [max(1, i-12), min(N, i+12)] => maxC ~ 24-25 dense across ALL 497 layers!
wins = [(max(1, i + 1 - 12), min(N, i + 1 + 12)) for i in range(N)]
with open("/tmp/p13_dense25.in", "w") as f:
    f.write(f"{N} {L0} {B}\n")
    for a in agents: f.write(" ".join(a) + "\n")
    for i in range(N): f.write(" ".join(S[i*N:(i+1)*N]) + "\n")
    for i in range(N): f.write(" ".join(R[i*N:(i+1)*N]) + "\n")
    f.write("0\n")
    for l, r in wins: f.write(f"{l} {r}\n")
print("Wrote /tmp/p13_dense25.in (N=497, M=0, dense width 25 at every layer)")
EOF

echo "=== 3. fake_clock byte-for-byte identity: solver_v39c == versions/compact/v39c AND v39c == v39b on non-narrow ==="
python3 - <<'EOF'
import subprocess, os
subprocess.check_call(["python3", "research/experiments/v50/fake_clock.py", "research/sources/former_names/solver_v39c.cpp", "/tmp/fc_v39c_r.cpp"])
r = open("/tmp/fc_v39c_r.cpp").read()
ri = r.index("#else\nstatic double elapsed(){") + len("#else\nstatic double elapsed(){")
rd = 1; rj = ri
while rd > 0:
    if r[rj] == '{': rd += 1
    elif r[rj] == '}': rd -= 1
    rj += 1
body = r[ri:rj-1]

def patch_fc(src_path, dst_path):
    p = open(src_path).read()
    t = "#else\nstatic double elapsed(){"
    pi = p.index(t) + len(t)
    pd = 1; pj = pi
    while pd > 0:
        if p[pj] == '{': pd += 1
        elif p[pj] == '}': pd -= 1
        pj += 1
    open(dst_path, "w").write(p[:pi] + body + p[pj-1:])

patch_fc("versions/compact/v39c.cpp", "/tmp/fc_v39c_p.cpp")
patch_fc("versions/compact/v39b.cpp", "/tmp/fc_v39b_p.cpp")
subprocess.check_call(["g++", "-O3", "-std=c++23", "/tmp/fc_v39c_r.cpp", "-o", "/tmp/fc_v39c_r"])
subprocess.check_call(["g++", "-O3", "-std=c++23", "/tmp/fc_v39c_p.cpp", "-o", "/tmp/fc_v39c_p"])
subprocess.check_call(["g++", "-O3", "-std=c++23", "/tmp/fc_v39b_p.cpp", "-o", "/tmp/fc_v39b_p"])

for f in ["research/tests/ex/ex1.in", "research/tests/ex/ex2.in",
          "bin/cf_local/cases/s1217a/p03_s00_N497.in",
          "bin/cf_local/cases/s1217a/p07_s00_N87.in",
          "bin/cf_local/cases/s1217a/p10_s00_N497.in",
          "bin/cf_local/cases/s1217a/p13_s00_N497.in",
          "/tmp/p13_wide.in",
          "/tmp/p13_dense25.in",
          "bin/cf_local/cases/s1217a/p23_s00_N497.in"]:
    env = {"ROUTE_TL": "2.0", "ROUTE_RNG": "12345", "FAKE_STEP": "0.0005"}
    o1 = subprocess.check_output(["/tmp/fc_v39c_r"], stdin=open(f), env=env)
    o2 = subprocess.check_output(["/tmp/fc_v39c_p"], stdin=open(f), env=env)
    print(f"  v39c_r vs v39c_p {os.path.basename(f):16s}: {'BYTE-IDENTICAL' if o1 == o2 else 'MISMATCH!!'}")
    assert o1 == o2

for f in ["bin/cf_local/cases/s1217a/p03_s00_N497.in",
          "bin/cf_local/cases/s1217a/p10_s00_N497.in",
          "bin/cf_local/cases/s1217a/p23_s00_N497.in"]:
    env = {"ROUTE_TL": "2.0", "ROUTE_RNG": "12345", "FAKE_STEP": "0.0005"}
    ob = subprocess.check_output(["/tmp/fc_v39b_p"], stdin=open(f), env=env)
    oc = subprocess.check_output(["/tmp/fc_v39c_p"], stdin=open(f), env=env)
    print(f"  v39b_p vs v39c_p {os.path.basename(f):16s}: {'BYTE-IDENTICAL' if ob == oc else 'MISMATCH!!'}")
    assert ob == oc
EOF

echo "=== 4. ASan + UBSan on versions/compact/v39c.cpp ==="
g++ -O2 -std=c++23 -fsanitize=address,undefined -fno-omit-frame-pointer versions/compact/v39c.cpp -o /tmp/v39c_san
for f in research/tests/ex/ex1.in research/tests/ex/ex2.in \
         bin/cf_local/cases/s1217a/p07_s00_N87.in \
         bin/cf_local/cases/s1217a/p07_s01_N87.in \
         bin/cf_local/cases/s1217a/p13_s00_N497.in \
         /tmp/p13_wide.in \
         /tmp/p13_dense25.in \
         bin/cf_local/cases/s1217a/p20_s00_N497.in \
         bin/cf_local/cases/s1217a/p03_s00_N497.in; do
    ROUTE_TL=1.0 /tmp/v39c_san < "$f" > /tmp/san.out
    ok=$(bin/scorer "$f" /tmp/san.out | grep "valid:" | awk '{print $2}')
    pts=$(bin/scorer "$f" /tmp/san.out | grep "points:" | awk '{print $2}')
    echo "  ASan/UBSan $(basename $f): valid=$ok points=$pts"
    [ "$ok" = "yes" ]
done

echo "=== 5. Docker GCC 14.2 & 13.2 (-std=c++20 & -std=c++23) + -DMOCK_WIN ==="
DOCKER=/Applications/Docker.app/Contents/Resources/bin/docker
for img_tag in \
    "gcc14.2|gcc@sha256:82549aa8f90ada3236a8be70c74543132a76662ef33f0c3271ed802b81584a82" \
    "gcc13.2|gcc@sha256:1a329d91cbe1d4b38053041a5f5606b428f3d9ff851592eaf968e0286df32c4b"; do
    lbl="${img_tag%%|*}"; img="${img_tag#*|}"
    echo "--- Docker $lbl ---"
    $DOCKER run --rm --platform linux/amd64 -v /Users/ameya/Downloads/files:/w -w /w "$img" bash -c '
        set -e
        for std in c++20 c++23; do
            g++ -O2 -std=$std versions/compact/v39c.cpp -o /tmp/v39c_${std}
            ROUTE_TL=0.5 /tmp/v39c_${std} < research/tests/ex/ex1.in > /dev/null
            ROUTE_TL=0.5 /tmp/v39c_${std} < bin/cf_local/cases/s1217a/p13_s00_N497.in > /dev/null
            ROUTE_TL=0.5 /tmp/v39c_${std} < bin/cf_local/cases/s1217a/p07_s00_N87.in > /dev/null
            echo "  -std=$std compiled & ran OK"
        done
    '
done
g++ -O3 -march=native -std=c++23 -DMOCK_WIN versions/compact/v39c.cpp -o /tmp/v39c_mockwin
echo "  -DMOCK_WIN compiled OK"

echo "=== 6. Single-worker Release-Time & Peak RSS (including worst-case N=497 dense25) ==="
for f in bin/cf_local/cases/s1217a/p03_s00_N497.in \
         bin/cf_local/cases/s1217a/p07_s00_N87.in \
         bin/cf_local/cases/s1217a/p07_s01_N87.in \
         bin/cf_local/cases/s1217a/p13_s00_N497.in \
         /tmp/p13_wide.in \
         /tmp/p13_dense25.in; do
    /usr/bin/time -l bin/v39c_packed < "$f" > /tmp/relc.out 2> /tmp/relc.time
    tm=$(grep "real" /tmp/relc.time | awk '{print $1"s real, "$3"s user"}')
    rss=$(grep "maximum resident set size" /tmp/relc.time | awk '{printf "%.1f MB", $1/1048576}')
    sc=$(bin/scorer "$f" /tmp/relc.out | grep -E "valid:|points:" | tr '\n' ' ')
    echo "  $(basename $f): $tm | RSS=$rss | $sc"
done
echo "ALL VERIFICATION CHECKS PASSED!"
