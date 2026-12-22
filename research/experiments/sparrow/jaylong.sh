set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/jaybrush_cases.py
arms='kagu_min kagu_min:r dunlin_min dunlin_min:r v36d v38_original v38_original:r gallinule_min glissade_base cotinga_min sunangel_min greenlet_min glissade:0 glissade:1 glissade:17 glissade:513'
names=$(echo "$arms"|tr ' ' '\n'|awk 'NF && !/:r/ && !seen[$0]++'|paste -s -d, -)
tags=''
for pair in runoff:6056901 sandpit:6869464 forest:7682027 copse:8494590;do
  family=${pair%:*}
  tag=jaylong${family:0:1}
  SEED=${pair#*:} python3 "$D"/bench.py "$tag" @"$B"/"$family" 0 2.42 $arms
  tags="$tags $tag"
  python3 "$D"/release_pairs.py "$names" $tags |tee "$D"/"${tag}Total.txt"
  python3 "$D"/glissade_results.py $tags |tee "$D"/"${tag}Probe.txt"
done
