set -e
D=research/experiments/arcflow
python3 $D/outer.py
clang++ -march=native -O3 -std=c++23 $D/diagnose.cpp -o bin/measureTime
for t in .04 .065 .1;do
 ls bin/cf_local/cases/s1217a/*s00*.in |xargs -P5 -n1 sh -c 'f=$(basename "$1" .in);z=bin/cf_local/runs/screen90/${f};TAU='$t' bin/measureTime ${z}_v38_original.out ${z}_repeat38.out ${z}_v36d.out < "$1" |sed "s/^/$f /"' sh >$D/outer$t.log
 awk '{for(i=3;i<=12;i++)a[i]+=$i} END{printf("n %d ms %.2f | top1/5/20:",NR,a[4]/NR);for(i=5;i<=10;i++)printf(" %.2f",100*a[i]/a[3]);print " err",a[11]/NR,a[12]/NR}' $D/outer$t.log
done
