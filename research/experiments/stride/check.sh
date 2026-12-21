set -eu
tag=$1
d=bin/stride
for f in bin/cf_local/cases/contrast100/p{23,13}_s00_N497.in;do
 p=$(basename "$f" .in)
 /usr/bin/time -l "$d/$tag" <"$f" >"$d/$tag-$p.out" 2>"$d/$tag-$p.rss"
 "$d/score" "$f" "$d/$tag-$p.out" >"$d/$tag-$p.score"
 head -1 "$d/$tag-$p.score"
 grep -E 'real|maximum resident set' "$d/$tag-$p.rss"
done
