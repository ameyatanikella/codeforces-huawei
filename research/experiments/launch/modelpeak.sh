set -eu
D=research/experiments/launch
B=bin/launch
for name in meridian sundial;do
 for f in bin/cf_local/cases/s1217a/p{23,13}_s00_N497.in;do
  p=$(basename "$f" .in)
  /usr/bin/time -l "$B/$name" <"$f" >"$B/$name.$p.out" 2>"$D/$name.$p.rss"
  bin/scorer "$f" "$B/$name.$p.out" >"$D/$name.$p.score"
  head -1 "$D/$name.$p.score"
  grep -E 'real|maximum resident set' "$D/$name.$p.rss"
 done
done
