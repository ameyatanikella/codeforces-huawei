set -eu
D=research/experiments/altitude
B=bin/altitude
for f in bin/cf_local/cases/s1217a/p{23,13}_s00_N497.in;do
 p=$(basename "$f" .in)
 /usr/bin/time -l "$B/${1}" <"$f" >"$B/${1}.$p.out" 2>"$D/${1}-$p.rss"
 bin/scorer "$f" "$B/${1}.$p.out" >"$D/${1}-$p.score"
 head -1 "$D/${1}-$p.score"
 grep -E 'real|maximum resident set' "$D/${1}-$p.rss"
done
