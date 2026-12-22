set -euo pipefail
D=research/experiments/altitude
B=bin/altitude
python3 research/experiments/quarry/equivalence.py altitude updraft v39b glide > "$D/equal.log"
cat "$D/equal.log"
python3 "$D/verify_selection.py" | tee "$D/selection.log"
for tag in altitude updraft glide;do
 clang++ -O3 -std=c++23 -march=native versions/compact/"$tag".cpp -o "$B/$tag" &
 ids="$! ${ids-}"
done
for i in $ids;do wait "$i";done
for tag in altitude updraft glide;do
 bash "$D/safety.sh" "$tag" > "$D/$tag.san" &
 sp="$! ${sp-}"
done
for i in $sp;do wait "$i";done
grep -ch 'valid: yes' "$D"/*.san
for tag in altitude updraft glide;do
 python3 "$D/valid.py" "$tag" | tee "$D/$tag.valid"
done
