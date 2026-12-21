set -e
D=research/experiments/oriel915
B=bin/oriel915
python3 $D/publish.py oriel02
python3 $D/bench.py hold1 'loose41137:1,spread90531:2,dag2573:2,high611413:1,s1217a:3,budget23481:1' 2.4 kagu kagu:r oriel01@2.445 oriel02@2.445 lean
python3 $D/paired.py hold1 kagu,kagu:r
