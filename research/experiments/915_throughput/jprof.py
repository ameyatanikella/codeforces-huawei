#!/usr/bin/env python3
"""jwalk.py SRC NAME [cut,cut..] : the real submission plus a built-in wide case; prints walk steps against time. Real clock."""
import sys,os,re,inspect
from pathlib import Path
os.chdir('/Users/ameya/Downloads/files');sys.path.insert(0,'research/experiments/sparrow')
import light,packseq as ps
from light import b
d=Path('research/experiments/915_throughput');src,name=sys.argv[1:3];cuts=[c for c in (sys.argv[3] if len(sys.argv)>3 else '').split(',') if c];s=(d/src).read_text()
def rep(a,b_,n=1):
    global s
    assert s.count(a)==n,(s.count(a),a);s=s.replace(a,b_)
def body(sig,new):
    global s
    assert s.count(sig)==1,(s.count(sig),sig);i=s.index(sig);k=s.index('{',i+len(sig)-1);q=0;p=k
    while True:
        q+=(s[p]=='{')-(s[p]=='}')
        if not q:break
        p+=1
    s=s[:k]+new+s[p+1:]
C={'go':(' void go(','{}'),'sweep':(' double sweep(','{return 0;}'),'mean':(' void meanCurves(','{}'),'solve':(' double solve(','{return 0;}'),'nodes':(' void nodes(','{}'),'msg':(' void messages(','{}'),
   'band':(' void apply(State&','{}'),'merge':('CW static void mergeChains(','{}'),'front':('CW static void frontierSearch(','{}'),'budget':('CW static void exactBudget(','{}'),'small':('CW static bool smallSearch(','{return false;}'),'window':('CW static void exactWindowDP(','{}')}
for c in cuts:body(*C[c])
rep('   double frac=(t-start)*invDur;fraction=frac;','   double frac=(t-start)*invDur;fraction=frac;if(mainPass&&frac>=mark){printf("%.2f %.1f %ld %.3f;",mark,1e3*t,iters,s.F());mark+=.1;}')
rep(' for(;;iters++){\n  AT(0);if((iters&255)==0){AT(6);\n   double t=elapsed();',' TLA=__builtin_ia32_rdtsc();double mark=0;for(;;iters++){\n  AT(0);if((iters&255)==0){AT(6);\n   double t=elapsed();')
i=s.index(' string buf;\n');s=s[:i]+' AT(0);uint64_t SU=0;for(int k=0;k<24;k++)SU+=TCY[k];printf("end %.0f F %.6f Mc %.0f ",1e3*elapsed(),BEST_F,SU*1e-6);for(int k=0;k<17;k++)printf("%d_%.1f_%ld ",k,100.*TCY[k]/SU,TCN[k]);\n return 0;\n}\n'
for f in b.glob(name+'*'):f.unlink()
code=inspect.getsource(light.squeeze).replace(' assert ps.cr(result)<=65536\n','')
exec(inspect.getsource(light.small).replace("'0123456789abcdefghijklmnopqrstuvwxyz'","'0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ'"),light.__dict__)
exec(code,light.__dict__);light.squeeze(name,s,618,65980)
t=(b/(name+'_min.cpp')).read_text();m=eval((b/(name+'_min.map')).read_text());sys.path.insert(0,str(d));from fixpre import fixpre;t=fixpre(t,m)
for f in b.glob(name+'*'):f.unlink()
RA=m.get('readAll','readAll');assert t.count(RA+'();')==1
t=t.replace(RA+'();','synth();T_START=chrono::steady_clock::now();CPU_START=clock();')
gen=r'''
static void synth(){
 uint64_t z=77;auto u=[&](){z^=z<<13;z^=z>>7;z^=z<<17;return double(z>>11)/9007199254740992.;};
 int n=497;string t;char q[64];vector<int>h(n);for(int i=0;i<n;i++)h[i]=i;
 for(int i=n-1;i>0;i--)swap(h[i],h[int(u()*(i+1))]);
 snprintf(q,64,"%d 200000 110274506791\n",n);t+=q;
 for(int i=0;i<n;i++){double a=u(),b=u(),c=u(),d=u(),e=u(),f=u();snprintf(q,64,"%.3f %d %d %d\n",a*100,int(30+80*b*b+(c<.1?d*4000:0)),int(1+exp(9*e)),int(1+exp(5*f)));t+=q;}
 for(int i=0;i<n*n;i++){double a=u(),b=u();snprintf(q,64,"%.3f ",i%(n+1)?(a<.9?b*9.5:b*100):0.);t+=q;}
 for(int i=0;i<n*n;i++){snprintf(q,64,"%.3f ",i%(n+1)?u():0.);t+=q;}
 t+="0\n";vector<int>l(n),r(n);
 for(int i=0;i<n;i++){double w=u(),b=u(),c=u();w=w<.38?2:1.2*b*b;l[h[i]]=max(1.,i+1-c*w*n);r[h[i]]=min(1.*n,i+1+(1-c)*w*n);if(w>1.9)l[h[i]]=1,r[h[i]]=n;}
 for(int i=0;i<n;i++){snprintf(q,64,"%d %d\n",l[i],r[i]);t+=q;}
 IN.assign(t.begin(),t.end());IN.push_back(0);IP=0;
}
'''
for k_ in ('IN','IP','T_START','CPU_START'):assert re.search(r'\b'+k_+r'\b',t),k_
macs=[l for l in t.split('\n') if l.startswith('#define ') and len(l.split()[1].split('(')[0])==1]
k=t.rindex('main(');k=t.rfind('}',0,k)+1
t=t[:k]+'\n'+'\n'.join('#undef '+l.split()[1].split('(')[0] for l in macs)+'\n'+re.sub(r'\n\s*','\n',gen)+'\n'.join(macs)+'\n'+t[k:]
(d/(name+'_local.cpp')).write_text(t)
# judge-only header, exactly as packsub.py does
k=t.rindex('static double elapsed()');i=t.index('#endif\n',k)+7;head,bod=t[:i],t[i:]
rest=head[head.index('#if defined(__GNUC__)'):]
def cut(x,a,b_):return x[x.index(a):x.index(b_,x.index(a))]
g=cut(rest,'#pragma GCC optimize','#else');u=cut(rest,'using namespace std;','#if defined(__x86_64__)')
x=rest[rest.index('#if defined(__x86_64__)'):];x=cut(x,'#pragma GCC target','#else').replace('#endif\n','')
z=cut(rest,'extern "C" __declspec','#else');e=rest[rest.index('static double elapsed()'):k];e=e[:e.index('#else')]
q='#include <bits/stdc++.h>\n'+g+u+x+z+e+bod
(d/(name+'.cpp')).write_text(q);print(name,'bytes with CRLF',len(q.encode())+q.count('\n'))
