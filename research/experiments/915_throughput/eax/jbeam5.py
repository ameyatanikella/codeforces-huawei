#!/usr/bin/env python3
"""jbeam.py OUT "WS" "KEY=VAL .." [GUIDE.h BEAM.h]: judge timing program for guide + beam on a built-in instance (input: any number)"""
import sys,re
out,ws,opts=sys.argv[1:4];gh=sys.argv[4] if len(sys.argv)>4 else 'guide5.h';bh=sys.argv[5] if len(sys.argv)>5 else 'beam5.h'
o=dict(x.split('=') for x in opts.split()) if opts else {}
syn=open('../synth.cpp').read();gen=syn[syn.index('static void synth'):syn.index('int main')]
gen=gen.replace('static void synth(){','static string synth(double wide){').replace('fputs(t.c_str(),stdout);','return t;').replace('u()*n*.45','pow(u(),1.7)*n*wide')
g=open(gh).read();b=open(bh).read()
s='''#include <bits/stdc++.h>
#include <x86intrin.h>
#pragma GCC optimize("O3,fast-math")
#pragma GCC target("avx2,fma,bmi,bmi2,lzcnt,popcnt")
using namespace std;typedef long long ll;
static int N;static ll L0,Bud,QQ;static vector<ll> O,PIN;static vector<int> lo,hi;static vector<vector<int>> succ,pred_;static double INV_B,extra=0;static vector<vector<int>> S_,R_;
static inline double sv(int a,int b){return S_[a][b]*.001;}static inline double rv(int a,int b){return R_[a][b]*.001;}
static unsigned long long LP_[8],lt;typedef double M_;
#define LAP(i) {auto t_=__rdtsc();LP_[i]+=t_-lt;lt=t_;}
static double elapsed(){return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count();}
'''+g+b+gen.replace('using namespace std;using ll=long long;','')+'''
static double ms(){return chrono::duration<double,milli>(chrono::steady_clock::now().time_since_epoch()).count();}
int main(){
 double seed;if(scanf("%lf",&seed)!=1)return 1;double wide=WIDE;
 istringstream f(synth(wide));f>>N>>L0>>Bud;O.resize(N);PIN=O;lo.resize(N);hi=lo;succ.resize(N);pred_.resize(N);INV_B=1./Bud;
 for(int i=0;i<N;i++){double q;ll o,p,po;f>>q>>o>>p>>po;QQ+=llround(q*1000);O[i]=o;PIN[i]=p;extra+=double(po)*o;}
 S_.assign(N,vector<int>(N));R_=S_;for(auto*m:{&S_,&R_})for(auto&r:*m)for(int&x:r){double d;f>>d;x=lround(d*1000);}
 int M;f>>M;for(int i=0;i<M;i++){int a,b;f>>a>>b;succ[a-1].push_back(b-1);pred_[b-1].push_back(a-1);}
 for(int i=0;i<N;i++){f>>lo[i]>>hi[i];lo[i]--;hi[i]--;}
 {vector<int> deg(N),o;for(int x=0;x<N;x++)deg[x]=pred_[x].size();for(int x=0;x<N;x++)if(!deg[x])o.push_back(x);
  for(size_t i=0;i<o.size();i++)for(int y:succ[o[i]]){lo[y]=max(lo[y],lo[o[i]]+1);if(!--deg[y])o.push_back(y);}
  for(int i=N-1;i>=0;i--)for(int y:succ[o[i]])hi[o[i]]=min(hi[o[i]],hi[y]-1);}
 vector<int> p(N);iota(p.begin(),p.end(),0);stable_sort(p.begin(),p.end(),[&](int a,int b){return lo[a]+hi[a]<lo[b]+hi[b];});
 static Guide G;static Beam B;B.init();double bt=BETA;B.occ=OCC;B.resolveEvery=RE;
 int ws[]={WS};int pass=0;
 for(int W:ws){double t0=ms();unsigned long long c0=__rdtsc();if(!pass){G.start(1/(QQ*.001+88.*(N-1)));G.curves(p.data());}else{G.curves(B.freeRoute.data());G.k0=-1;fill_n(G.want,N,1.);G.rescale(1/(QQ*.001+B.bestG));}
  int e0=G.evals;G.setBeta(bt);G.sweep(pass?3:6,12,8,.6);int e1=G.evals;double t1=ms();unsigned long long c1=__rdtsc();
  ll m0=B.made,r0=B.tried,q0=B.cands;memset(LP_,0,sizeof LP_);lt=__rdtsc();B.go(G,W);double t2=ms();unsigned long long c2=__rdtsc();
  printf("cyc per state: setup %.0f slot %.0f base %.0f lists %.0f scan %.0f child %.0f resolve %.0f cands per state %.2f\\n",LP_[0]/M_(B.made-m0),LP_[1]/M_(B.made-m0),LP_[2]/M_(B.made-m0),LP_[3]/M_(B.made-m0),LP_[4]/M_(B.made-m0),LP_[5]/M_(B.made-m0),LP_[6]/M_(B.made-m0),(B.cands-q0)/M_(B.made-m0));printf("W %d K %d pts %.4f guide %d evals %.1f ms %.0f kcyc per eval | beam %.1f ms made %.2fM tried %.2fM %.0f cyc per state, resolve evals %d\\n",W,G.K,B.best,e1-e0,t1-t0,(c1-c0)/1e3/(e1-e0),t2-t1,(B.made-m0)/1e6,(B.tried-r0)/1e6,double(c2-c1)/(B.made-m0+1),G.evals-e1);pass++;}
}
'''
d=dict(WIDE='.2',BETA='20',OCC='.8',HOR='8',RE='80');d.update(o)
for k,v in d.items():s=re.sub(r'(?<![A-Za-z_])%s(?![A-Za-z_])'%k,v,s)
s=re.sub(r'(?<![A-Za-z_])WS(?![A-Za-z_])',ws,s)
open(out,'w').write(s);print(out,len(s)+s.count('\n'))
