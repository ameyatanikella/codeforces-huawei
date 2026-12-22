set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
arms='dunlin_min dunlin_min:r kagu_min kagu_min:r v36d v38_original v38_original:r honeybird_min tody_min waxeye_min glidedun:0 glidedun:1 glidedun:17 glidedun:1025 glidedun:2049'
tags=''
for pair in runoff:1101171 sandpit:5871049 forest:6134137 copse:6482945;do
  family=${pair%:*}
  tag=airfoil${family:0:1}
  SEED=${pair#*:} python3 "$D"/bench.py "$tag" @"$B"/"$family" 1 2.42 $arms
  tags="$tags $tag"
  python3 "$D"/both.py $tags |tee "$D"/"${tag}Total.txt"
done
