#!/bin/bash
# eqref.sh SRC : build SRC with the step clock (exact arithmetic) and store its outputs in eq/ as the reference
# eqtest.sh SRC : same for SRC, compare with the reference
cd /Users/ameya/Downloads/files/research/experiments/915_throughput
C=/Users/ameya/Downloads/files/bin/cf_local/cases
CASES="plain1/basic_s01_N497 plain1/small_s00_N335 plain1/sparse_s00 plain1/tightwin_s00 plain1/dense_s00 plain1/tightcost_s00 hyp1/h003 hyp1/h017 hyp1/h040 hyp1/h071"
n=$(basename $2 .cpp); python3 fake.py $2 eq/$n.cpp && g++-16 -O2 -std=c++23 -ffp-contract=off eq/$n.cpp -o eq/$n 2>&1 | grep -E " error" && exit 1
run(){ f=$(ls $C/$3*.in | head -1); b=$(basename $f .in); FAKE_STEP=${STEP:-3e-4} STAT=1 ./eq/$1 < $f > eq/$2_$b.out 2> eq/$2_$b.err; }
for c in $CASES; do run $n $n $c & done; wait
ok=0; bad=0; for c in $CASES; do f=$(ls $C/$c*.in | head -1); b=$(basename $f .in)
 if [ $1 = ref ]; then mv eq/${n}_$b.out eq/REF_$b.out; mv eq/${n}_$b.err eq/REF_$b.err; else
 if cmp -s eq/REF_$b.out eq/${n}_$b.out; then ok=$((ok+1)); else bad=$((bad+1)); echo "DIFF $b: $(cut -d' ' -f1-2 eq/REF_$b.err) vs $(cut -d' ' -f1-2 eq/${n}_$b.err)"; fi; fi; done
if [ $1 = ref ]; then echo "reference stored"; else echo "$n: $ok same, $bad different"; paste -d' ' <(cat eq/REF_*.err) <(cat eq/${n}_*.err) | awk '{a+=$4;b+=$6;c+=$10;d+=$12}END{printf "instructions %.3f, cycles %.3f of Crowd\n",c/a,d/b}'; fi
