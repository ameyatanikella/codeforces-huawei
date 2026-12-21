# usage: cross.py INST OUT_A OUT_B -> common-interval cut points and the best child (exact DP over interval choices)
import sys,math
sys.argv_saved=sys.argv
exec(open('diag.py').read().split('I=load(sys.argv[1])')[0])
I=load(sys.argv[1])
pa=[int(x)-1 for x in open(sys.argv[2]).read().split()];pb=[int(x)-1 for x in open(sys.argv[3]).read().split()]
N=I['N'];S=I['S'];R=I['R']
cuts=[0];sa=set();sb=set();diff=0
for k in range(N):
    for v in (pa[k],):
        if v in sb: diff-=1
        else: diff+=1
        sa.add(v)
    v=pb[k]
    if v in sa: diff-=1
    else: diff+=1
    sb.add(v)
    if diff==0: cuts.append(k+1)
segs=[(cuts[i],cuts[i+1]) for i in range(len(cuts)-1)]
same=sum(1 for a,b in segs if pa[a:b]==pb[a:b]);ndiff=len(segs)-same
# DP over segments: state = which parent the previous segment came from (affects boundary link)
def segval(p,a,b,prevlast):
    g=0;e=0
    if prevlast is not None: g+=S[prevlast][p[a]];e+=R[prevlast][p[a]]
    for x,y in zip(p[a:b],p[a+1:b]): g+=S[x][y];e+=R[x][y]
    ctx=I['L0']+sum(I['O'][v] for v in pa[:a]);c=0
    for v in p[a:b]: c+=I['PIN'][v]*ctx+I['POUT'][v]*I['O'][v];ctx+=I['O'][v]
    return g,e,c
Qs=sum(I['Q'])
# linearize log(Q+G) around parent A's G for the DP (exact F recomputed after)
GA=comp(I,pa)['G'];w=1/(Qs+GA)
best={None:(0.0,[])}
for a,b in segs:
    nb={}
    for src,(val,ch) in best.items():
        prevlast=None if a==0 else (pa if src in (None,'A') else pb)[a-1]
        for name,p in (('A',pa),('B',pb)):
            g,e,c=segval(p,a,b,prevlast)
            v=val+w*g-0.002*e-c/I['B']
            if name not in nb or v>nb[name][0]: nb[name]=(v,ch+[name])
    best=nb
ch=max(best.values())[1]
child=[]
for (a,b),n in zip(segs,ch): child+=(pa if n=='A' else pb)[a:b]
assert sorted(child)==list(range(N))
FA=comp(I,pa)['F'];FB=comp(I,pb)['F'];FC=comp(I,child)['F']
print('%-16s segments %3d (differing %3d) | F_B-F_A %+.5f | child-best parent %+.5f (%+.3f%% points) | from B %d'%(
  sys.argv[1].split('/')[-1],len(segs),ndiff,FB-FA,FC-max(FA,FB),100*(math.exp(FC-max(FA,FB))-1),ch.count('B')))
