set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/ginkgo.py && bash "$D"/compile.sh ginkgo; } || exit 1; { python3 "$D"/gull.py gull barbet munia && bash "$D"/compile.sh gull gull_min barbet barbet_min munia munia_min; } || exit 1
{ python3 "$D"/check.py gull && python3 "$D"/check.py barbet && python3 "$D"/check.py munia && python3 "$D"/lexcmp.py gull barbet munia; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r falcon_min gull_min barbet_min munia_min redstart_min scaup_min cuckoo_min myna_min macaw_min dunlin_min thrush_min jay_min bittern_min'
bash "$D"/swing_probe.sh > "$B"/swing_probe.log 2>&1 || { tail -10 "$B"/swing_probe.log; echo "please check swing"; }
study="kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r falcon_min gull_min barbet_min munia_min $(printf 'ginkgo:%s ' {0..48}) dunlin_min"
SEED=4129193 python3 "$D"/bench.py ginkgoC @"$B"/canyon 2 1.87 $study
python3 "$D"/ginkgo_results.py ginkgoC
SEED=4481905 python3 "$D"/bench.py ginkgoP @"$B"/prairie 1 1.87 $study
python3 "$D"/ginkgo_results.py ginkgoC ginkgoP
SEED=4846474 python3 "$D"/bench.py ginkgoL @"$B"/lagoon 0 1.87 $study
SEED=5016147 python3 "$D"/bench.py ginkgoV @"$B"/vale 0 1.87 $study
python3 "$D"/ginkgo_results.py ginkgoC ginkgoP ginkgoL ginkgoV
