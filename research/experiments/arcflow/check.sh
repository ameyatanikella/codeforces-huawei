set -eu
D=research/experiments/arcflow
mkdir -p bin/checkchannel
python3 $D/pack.py research/sources/former_names/solver_channel.cpp versions/compact/channel.cpp
wc -lc versions/compact/channel.cpp
test $(wc -lc < versions/compact/channel.cpp | awk "{print \$1+\$2}") -le 65536
python3 research/experiments/v50/fake_clock.py research/sources/former_names/solver_channel.cpp bin/checkchannel/read.cpp
python3 - <<'PY'
s=open('versions/compact/channel.cpp').read()
key='#else\nstatic double elapsed(){'
assert s.count(key)==1
open('bin/checkchannel/packed.cpp','w').write(s.replace(key,key+' {static long long c=0;static double st=atof(getenv("FAKE_STEP")?getenv("FAKE_STEP"):"4e-5");return (double)(++c)*st;}'))
PY
clang++ -std=c++23 -O3 -march=native bin/checkchannel/read.cpp -o bin/checkchannel/read &
clang++ -std=c++23 -O3 -march=native bin/checkchannel/packed.cpp -o bin/checkchannel/packed &
clang++ -std=c++23 -O3 -march=native versions/compact/channel.cpp -o bin/checkchannel/release
wait
for f in research/tests/ex/ex*.in bin/cf_local/cases/s1217a/p{03,07,10,13,23}_s00*.in;do
 for i in read packed;do FAKE_STEP=.0004 ROUTE_TL=2 bin/checkchannel/$i < "$f" > bin/checkchannel/$i.out;done
 cmp bin/checkchannel/read.out bin/checkchannel/packed.out
 bin/scorer "$f" bin/checkchannel/packed.out | grep "valid: yes"
done
