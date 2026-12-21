set -eu
d=research/experiments/aurora
bash $d/build.sh binding fix bill cap slide link safe proofs binding
for seed in 12345 87643 236639 731509; do
 ROUTE_RNG=$seed bin/stride/binding < "$d/binding.in" > bin/stride/binding.out
 bin/stride/score "$d/binding.in" bin/stride/binding.out
done
