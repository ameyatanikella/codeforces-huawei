set -e
D=research/experiments/arcflow
python3 $D/testflow.py
clang++ -march=native -O3 -std=c++23 $D/measure.cpp -o bin/measureFlow
for t in .065 .14 .26;do
 ls bin/cf_local/cases/s1217a/*s00*.in |xargs -P5 -n1 sh -c 'f=$(basename "$1" .in);z=bin/cf_local/runs/screen90/${f};TAU='$t' bin/measureFlow ${z}_v38_original.out ${z}_repeat38.out ${z}_v36d.out < "$1" |sed "s/^/$f /"' sh >$D/measure$t.log
 awk '{for(i=3;i<=12;i++)a[i]+=$i} END{printf("n %d ms %.2f | top1/5/20:",NR,a[4]/NR);for(i=5;i<=10;i++)printf(" %.2f",100*a[i]/a[3]);print " err",a[11]/NR,a[12]/NR}' $D/measure$t.log
done
