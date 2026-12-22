set -e
E=research/experiments/915_diversity3
for f in bin/cf_local/cases/diversity3915/*_s02*.in; do ROUTE_TL=.13 $E/${1}release <$f >$E/$1.test && bin/scorer "$f" $E/$1.test|grep 'valid: yes'; done |sort|uniq -c
f=bin/cf_local/cases/diversity3915/p10_s02_N497.in
/usr/bin/time -p $E/${1}release <$f >$E/$1.time.out 2>$E/$1.time.log
head -3 $E/$1.time.log
bin/scorer $f $E/$1.time.out|head -3
