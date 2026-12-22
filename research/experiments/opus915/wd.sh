# wd.sh OUT W cases... -- settings from stdin (space separated env, commas inside)
o=$1;W=$2;shift 2;st=$(cat);for e in $st;do for f in "$@";do echo "$f $e";done;done | xargs -P8 -L1 bash -c 'r=$(env KMX=2 DBG=1 WW='$W' ${1//,/ } '${BIN:-./wide2}' < ../../../bin/cf_local/cases/$0.in 2>&1 | grep -o "pass 1 best [-0-9.]* free [-0-9.]* t [0-9.]*"); echo "$0 $1 $r"' > $o
python3 - $o <<'P'
import sys,collections
d=collections.defaultdict(dict);t={}
for l in open(sys.argv[1]):
    x=l.split()
    if len(x)<9: d[x[1]][x[0]]=float('nan');continue
    d[x[1]][x[0]]=float(x[5]);t[x[1],x[0]]=float(x[9])
ks=list(d);cs=sorted({c for v in d.values() for c in v});b=d['ZZ=1']
print('case        base | '+' | '.join(ks[0:]))
for c in cs: print(c[-15:-5],'%.3f'%b.get(c,0),' '.join('%s%+.3f'%('',d[k].get(c,float('nan'))-b.get(c,0)) for k in ks))
P
