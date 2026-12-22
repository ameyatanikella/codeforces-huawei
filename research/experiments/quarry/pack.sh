set -eu
D=research/experiments/quarry
python3 $D/freeze.py
for name in quarry strata36;do
 cp "$D/$name.cpp" "research/sources/former_names/solver_$name.cpp"
 python3 research/experiments/v36/packseq.py "$D/$name.cpp" "versions/compact/$name.cpp"
done
