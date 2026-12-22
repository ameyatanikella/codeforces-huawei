set -eu
D=research/experiments/v90
mkdir -p bin/check90
python3 research/experiments/v65/pack.py research/sources/former_names/solver_v90.cpp versions/compact/v90.cpp
wc -lc versions/compact/v90.cpp
python3 research/experiments/v50/fake_clock.py research/sources/former_names/solver_v90.cpp bin/check90/read.cpp
python3 - <<'PY'
s=open('versions/compact/v90.cpp').read()
key='#else\nstatic double elapsed(){'
assert s.count(key)==1
open('bin/check90/packed.cpp','w').write(s.replace(key,key+' {static long long c=0;static double st=atof(getenv("FAKE_STEP")?getenv("FAKE_STEP"):"4e-5");return (double)(++c)*st;}'))
PY
clang++ -std=c++23 -O3 -march=native bin/check90/read.cpp -o bin/check90/read &
clang++ -std=c++23 -O3 -march=native bin/check90/packed.cpp -o bin/check90/packed &
clang++ -std=c++23 -O3 -march=native versions/compact/v90.cpp -o bin/check90/release
wait
for f in research/tests/ex/ex*.in bin/cf_local/cases/s1217a/p{03,07,10,13,23}_s00*.in;do
 for i in read packed;do FAKE_STEP=.0004 ROUTE_TL=2 bin/check90/$i < "$f" > bin/check90/$i.out;done
 cmp bin/check90/read.out bin/check90/packed.out
 bin/scorer "$f" bin/check90/packed.out | head -1
done
