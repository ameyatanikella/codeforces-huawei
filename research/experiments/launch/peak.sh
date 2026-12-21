set -eu
D=research/experiments/launch
B=bin/launch
for f in bin/cf_local/cases/s1217a/p{23,13}_s00_N497.in;do
 p=$(basename "$f" .in)
 /usr/bin/time -l "$B/helix" <"$f" >"$B/helix.$p.out" 2>"$D/$p.rss"
 bin/scorer "$f" "$B/helix.$p.out" >"$D/$p.score"
 head -1 "$D/$p.score"
 grep -E 'real|maximum resident set' "$D/$p.rss"
done
