set -eu
D=research/experiments/launch
python3 research/experiments/quarry/equivalence.py sundial meridian > "$D/hullequal.log" 2>&1
for name in meridian sundial;do
 sed "s/helix/$name/g" "$D/safety.sh" > "$D/test-$name.sh"
 bash "$D/test-$name.sh" > "$D/san-$name.log" 2>&1
done
cat "$D/hullequal.log"
grep -hc 'valid: yes' "$D"/san-*.log
