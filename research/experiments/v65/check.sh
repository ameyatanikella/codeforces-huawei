set -eu
D=research/experiments/v65
mkdir -p bin/check65
python3 $D/pack.py research/sources/former_names/solver_v65.cpp versions/compact/v65.cpp
wc -lc versions/compact/v65.cpp
python3 research/experiments/v50/fake_clock.py research/sources/former_names/solver_v65.cpp bin/check65/read.cpp
python3 - <<'PY'
s=open('versions/compact/v65.cpp').read()
key='#else\nstatic double elapsed(){'
assert s.count(key)==1
open('bin/check65/packed.cpp','w').write(s.replace(key,key+' {static long long c=0;static double st=atof(getenv("FAKE_STEP")?getenv("FAKE_STEP"):"4e-5");return (double)(++c)*st;}'))
PY
clang++ -std=c++23 -O3 -march=native bin/check65/read.cpp -o bin/check65/read &
clang++ -std=c++23 -O3 -march=native bin/check65/packed.cpp -o bin/check65/packed &
clang++ -std=c++23 -O3 -march=native versions/compact/v65.cpp -o bin/check65/release
wait
for f in research/tests/ex/ex*.in bin/cf_local/cases/s1217a/p{03,07,10,13,23}_s00*.in;do
 for i in read packed;do FAKE_STEP=.0004 ROUTE_TL=2 bin/check65/$i < "$f" > bin/check65/$i.out;done
 cmp bin/check65/read.out bin/check65/packed.out
 bin/scorer "$f" bin/check65/packed.out | head -1
done
