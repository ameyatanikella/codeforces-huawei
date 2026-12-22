set -e
x=bin/crest914/$1
wc -lc versions/compact/$1.cpp
for p in research/tests/ex/*.in bin/stride/coast100/p{01,05,15,23}_s03*.in; do
 ROUTE_TL=1.8 /usr/bin/time -l $x < "$p" > $x.out 2>$x.rss
 echo -n "$p "; bin/scorer "$p" $x.out|tail -1
 grep 'maximum resident' $x.rss
done
