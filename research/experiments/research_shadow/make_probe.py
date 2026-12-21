#!/usr/bin/env python3
"""Build a Custom Invocation speed probe from the submitted V17 (dense-gate) source.

usage: make_probe.py OUT.cpp "N=497 seed=1 edges=4 ..."   (knobs as in calib/gen_param.py; see GEN below)

Changes to ../research_family/solver_v17_densegate_submit.cpp:
  * readAll() generates the instance in memory (splitmix64 RNG; no stdin), so paste the file with EMPTY input.
    Supported knobs: N seed L0 omu osig omax pin pout pinlog qmax hnoise slack gexp gscale clus ncl plant chain anti
    rcorr rmax edges span win. Not supported (ignored): smooth, otail, bmode, chainfrac. The probe instance is its
    own reference, so it only needs to be of the right type, not identical to a shadow instance.
  * the time target is 2.0 s instead of 4.55 s (CPU budget, as on the judge);
  * debug prints are removed and the route is replaced by one line:
      chk N M gen(CPU s spent generating) it1/a1 (main-pass anneal iterations / process CPU s inside the pass) it2/a2 (reheat) F pts cpu wall
The annealing code itself is unchanged, so it1/a1 judge vs local is the speed ratio for this instance type.
"""
import re, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
SRC = HERE.parent / "research_family" / "solver_v17_densegate_submit.cpp"

GEN = r'''static const char*PKS=" @KNOBS@ ";
static uint64_t PS;
static uint64_t pr(){uint64_t z=(PS+=0x9E3779B97F4A7C15ULL);z=(z^(z>>30))*0xBF58476D1CE4E5B9ULL;z=(z^(z>>27))*0x94D049BB133111EBULL;return z^(z>>31);}
static double pu(){return(pr()>>11)*(1.0/9007199254740992.0);}
static int pq(int n){return(int)(pu()*n);}
static double pg(){double u=pu()+1e-300,v=pu();return sqrt(-2*log(u))*cos(6.283185307179586*v);}
static double PK(const char*k,double d){char b[40];snprintf(b,40," %s=",k);const char*p=strstr(PKS,b);return p?atof(p+strlen(b)):d;}
static void readAll(){
int n=(int)PK("N",500);PS=(uint64_t)PK("seed",1);
double omu=PK("omu",6.5),osg=PK("osig",1),omx=PK("omax",3000),hin=PK("pin",200),hou=PK("pout",200),qmx=PK("qmax",100),hn=PK("hnoise",99),ge=PK("gexp",1),gs=PK("gscale",1),cl=PK("clus",0),rc=PK("rcorr",0),rm=PK("rmax",1),pl=PK("plant",0);
int lg=(int)PK("pinlog",0),ncl=max(1,(int)PK("ncl",8)),L=(int)PK("chain",0),an=(int)PK("anti",1),sp=(int)PK("span",0);ll l0=(ll)PK("L0",2000);
vector<int>O(n),pi(n),po(n),h(n),pos(n),g(n);vector<double>Q(n),key(n),S((size_t)n*n),R((size_t)n*n);
auto lu=[&](double hi){return lg?max(1,min((int)hi,(int)exp(pu()*log(hi)))):1+pq((int)hi);};
for(int a=0;a<n;a++)O[a]=(int)min(omx,exp(omu+osg*pg()));
for(int a=0;a<n;a++)pi[a]=lu(hin);
for(int a=0;a<n;a++)po[a]=lu(hou);
for(int a=0;a<n;a++){Q[a]=pu()*qmx;key[a]=log((O[a]+1.0)/pi[a])+hn*pg();h[a]=a;g[a]=pq(ncl);}
sort(h.begin(),h.end(),[&](int a,int b){return key[a]<key[b];});
for(int k=0;k<n;k++)pos[h[k]]=k;
for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(i!=j){double u=pow(pu(),ge);if(cl>0)u=(1-cl)*u+cl*(g[i]==g[j])*(.8+.2*pu());double v=100*gs*u;S[(size_t)i*n+j]=v;R[(size_t)i*n+j]=rm*((1-rc)*pu()+rc*min(1.0,v/100));}
auto put=[&](int a,int b,double lo,double w,double r){S[(size_t)a*n+b]=lo+w*pu();R[(size_t)a*n+b]=r*pu();};
if(pl>0){vector<int>q=h;for(int t=0;t<n/4;t++){int k=pq(max(1,n-1));if(k+1<n)swap(q[k],q[k+1]);}for(int k=0;k+1<n;k++)if(pu()<pl)put(q[k],q[k+1],95,5,.02);}
if(L>=2){vector<int>q(n);iota(q.begin(),q.end(),0);for(int k=n-1;k>0;k--)swap(q[k],q[pq(k+1)]);
for(int c=0;c+1<n;c+=L){int e=min(n,c+L);auto rt=[&](int a){return(O[a]+1.0)/pi[a];};
if(an==1)sort(q.begin()+c,q.begin()+e,[&](int a,int b){return rt(a)>rt(b);});else if(an==0)sort(q.begin()+c,q.begin()+e,[&](int a,int b){return rt(a)<rt(b);});
for(int k=c;k+1<e;k++)put(q[k],q[k+1],90,10,.02);}}
int M=min(5000,(int)(PK("edges",.5)*n));vector<char>E((size_t)n*n,0);vector<pair<int,int>>ed;
for(long t=0;(int)ed.size()<M&&t<50L*M+100&&n>=2;t++){int i=pq(n),j=pq(n);if(i==j)continue;if(i>j)swap(i,j);if(sp&&j-i>sp)continue;if(!E[(size_t)h[i]*n+h[j]]){E[(size_t)h[i]*n+h[j]]=1;ed.push_back({h[i],h[j]});}}
int wm=(int)(PK("win",.5)*n);ll ctx=l0,c=0;for(int a:h){c+=pi[a]*ctx+po[a]*(ll)O[a];ctx+=O[a];}
string s;char b[64];snprintf(b,64,"%d %lld %lld\n",n,l0,max(c,(ll)(c*PK("slack",2))));s+=b;
for(int a=0;a<n;a++){snprintf(b,64,"%.3f %d %d %d\n",Q[a],O[a],pi[a],po[a]);s+=b;}
for(int m=0;m<2;m++)for(int i=0;i<n;i++)for(int j=0;j<n;j++){snprintf(b,64,"%.3f%c",i==j?0.0:(m?R:S)[(size_t)i*n+j],j+1<n?' ':'\n');s+=b;}
s+=to_string(ed.size())+"\n";for(auto&e:ed)s+=to_string(e.first+1)+" "+to_string(e.second+1)+"\n";
for(int a=0;a<n;a++){int k=pos[a],w=pq(wm+1);s+=to_string(max(0,k-pq(w+1))+1)+" "+to_string(min(n-1,k+pq(w+1))+1)+"\n";}
IN.assign(s.begin(),s.end());IN.push_back(0);uint32_t f=2166136261u;for(char x:s)f=(f^(uint8_t)x)*16777619u;PCHK=f;PGEN=processCPU();
}
'''


def build(knobs):
    s = SRC.read_text()

    def sub(pattern, repl, count=1, flags=re.S):
        nonlocal s
        s2, k = re.subn(pattern, lambda m: repl, s, count=count, flags=flags)
        assert k == count, (pattern, k)
        s = s2

    sub(r"static void readAll\(\)\{\n.*?IN\.push_back\(0\);\n\}\n", GEN.replace("@KNOBS@", knobs))
    sub(r"static bool VERBOSE=false;\n", "static bool VERBOSE=false;\nstatic long IT1=0,IT2=0;static double AD1=0,AD2=0,PGEN=0;static uint32_t PCHK=0;\n")
    sub(r"double start=elapsed\(\),invDur=", "double pc0=processCPU(),start=elapsed(),invDur=")
    sub(r'if\(VERBOSE\)fprintf\(stderr,"anneal: [^;]*\);',
        "if(mainPass){IT1+=iters;AD1+=processCPU()-pc0;}else{IT2+=iters;AD2+=processCPU()-pc0;}")
    s, k = re.subn(r"if\(VERBOSE\)fprintf\(stderr,[^;]*\);", "", s)
    sub(r'const double TL=atof\(envs\("ROUTE_TL","4\.55"\)\);', 'const double TL=atof(envs("ROUTE_TL","2.0"));')
    sub(r"string buf;\nfor\(int k=0;k<N;k\+\+\)\{buf\+=to_string\(out\[k\]\+1\);buf\+=k\+1<N\?' ':'\\n';\}\nfputs\(buf\.c_str\(\),stdout\);\n",
        'printf("chk=%08x N=%d M=%d gen=%.2f it1=%ld a1=%.3f it2=%ld a2=%.3f F=%.5f pts=%.3f cpu=%.2f wall=%.2f\\n",PCHK,N,(int)out.size()>0?(int)[]{int m=0;for(auto&r:succ)m+=(int)r.size();return m;}():0,PGEN,IT1,AD1,IT2,AD2,BEST_F,100.0*exp(BEST_F)*(U>0?1.0/U:1.0),processCPU(),chrono::duration<double>(chrono::steady_clock::now()-T_START).count());\n')
    # Join lines to fit the 64 KB limit (judge counts CRLF). Preprocessor lines stay on their own lines.
    out = []
    for line in s.split("\n"):
        if not out or line.startswith("#") or out[-1].startswith("#") or not line or len(out[-1]) > 4000:
            out.append(line)
        else:
            out[-1] += ("" if out[-1].endswith((";", "{", "}")) else " ") + line
    return "\n".join(out)


def main():
    out, knobs = sys.argv[1], sys.argv[2]
    s = build(knobs)
    Path(out).write_text(s)
    b = s.encode()
    lines = b.count(b"\n")
    print(f"{out}: LF bytes {len(b)}, lines {lines}, judge count {len(b) + lines}, headroom {65536 - len(b) - lines}")


if __name__ == "__main__":
    main()
