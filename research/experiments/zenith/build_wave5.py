import subprocess
from pathlib import Path

BASE_SRC = Path('research/sources/former_names/solver_summit.cpp').read_text()

def rep(s, a, b):
    assert s.count(a) == 1, f"Pattern not unique ({s.count(a)}): {a[:80]!r}"
    return s.replace(a, b)

def build_exe(name, src):
    cpp = Path(f'bin/zenith/{name}.cpp')
    exe = Path(f'bin/zenith/{name}')
    cpp.write_text(src)
    subprocess.run(['g++', '-O3', '-march=native', '-std=c++23', '-Wall', '-Wno-unused-variable', '-Wno-unused-but-set-variable', str(cpp), '-o', str(exe)], check=True)
    print(f"Built {exe}")

def add_coal_chain(s, cap=6, span4=False):
    old = '   int k0=i>j?max(a+1,b-gap):max(0,a-gap),k1=i>j?min(b-1,a+gap):min(N,b+gap);'
    new = f'''   int g0=gap,g1=gap;
   if(gap==2){{
    g0=min({cap},max(2,i>0?coalBwd[s.p[i-1]]:2));
    g1=min({cap},max(2,j<N?coalFwd[s.p[j]]:2));
   }}
   int k0=i>j?max(a+1,b-g0):max(0,a-g0),k1=i>j?min(b-1,a+g1):min(N,b+g1);'''
    s = rep(s, old, new)
    if span4:
        s = rep(s, 'nextK=30;stepK=5;origin=.34;', 'nextK=32;stepK=4;origin=.34;')
    return s

def add_mirror_coal_fix(s):
    return rep(s, 'swap(res[i],bid[i]);xc[i]=0;', 'swap(res[i],bid[i]);swap(coalFwd[i],coalBwd[i]);xc[i]=0;')

def add_coal_braid_pivot(s):
    # 1. In braid(): use coalFwd/coalBwd 25% of the time so 4-cut swaps also move intact chains!
    old_b = '''  uint64_t w=r.next();int i=1+int(((w>>32)*width)>>32);
  int k=(w&15)<(unsigned)bias?i:1+int(((w>>8&65535)*width)>>16);'''
    new_b = '''  uint64_t w=r.next();int i=1+int(((w>>32)*width)>>32);
  int k=(w&15)<(unsigned)bias?i:1+int(((w>>8&65535)*width)>>16);
  if((w&96)==0){
   bool bw=(w&16)!=0;
   i=min(8,bw?coalBwd[s.p[x-1]]:coalFwd[s.p[x]]);
   k=min(8,bw?coalBwd[s.p[y-1]]:coalFwd[s.p[y]]);
  }'''
    s = rep(s, old_b, new_b)
    # 2. In Pivot::choose(): also try coalition length if > outer (5) and <= 10!
    old_p = '    else for(int len=1;len<=min(n-shift,outer);len++){'
    new_p = '''    else {
     int cl=side?coalFwd[s.p[i]]:coalBwd[s.p[i-1]];
     int maxL=min(n-shift,outer);
     int extraL=(cl>outer&&cl<=min(n-shift,10))?cl:0;
     for(int step0=1;step0<=maxL+(extraL?1:0);step0++){
      int len=(step0<=maxL)?step0:extraL;'''
    s = rep(s, old_p, new_p)
    s = rep(s, '     q.put({money,g*slope-r*.000002-money*price*INV_B-diff*pressure,c,g,r,diff});\n    }',
               '     q.put({money,g*slope-r*.000002-money*price*INV_B-diff*pressure,c,g,r,diff});\n    }\n    }')
    return s

def add_smarter_coalitions(s):
    # Slightly longer natural chains (48% cut instead of 58%) + regret-aware ev
    s = rep(s, 'ev[i]=sv(a,b)*s.invQG-0.002*rv(a,b);',
               'ev[i]=sv(a,b)*s.invQG-0.002*rv(a,b)-0.35*(res[a]+bid[b]);')
    s = rep(s, 'int qidx=((N-1)*58)/100;', 'int qidx=((N-1)*48)/100;')
    return s

def add_minimal_costband_and_dp(s):
    # ONLY add exact Smith costSav to Band::prepare + top-4 candidates (KEEP exact width=244, degree=15, cap=6, mix=1.37!)
    s = rep(s, 'double z=delta-disp*unit*(.014*abs(pi[k]-pi[j])+.2*min(4,max({0,job[j].early-pi[k],pi[k]-job[j].late})));',
               '''double costSav=0.0;
     if(j>k){
      ll dC=(pp[j]-pp[k])*job[j].o-(po[j]-po[k])*job[j].p;
      costSav=-double(dC)*INV_B;
     }
     double z=delta+0.55*costSav-disp*unit*(.014*abs(pi[k]-pi[j])+.2*min(4,max({0,job[j].early-pi[k],pi[k]-job[j].late})));''')
    s = rep(s, 'int n=1,best=-1,ix=0;double high=1.e-12,low=-1.;int owner=0,id0=-1;',
               'int n=1,ix=0;double low=-1.;struct Cand{double sc;int k,ow,id;};Cand tops[4]={{1e-12,-1,0,-1},{1e-12,-1,0,-1},{1e-12,-1,0,-1},{1e-12,-1,0,-1}};')
    s = rep(s, '''     if(tail.a==suffix.a&&tail.b==suffix.b){
      double cost=d+value[i][k+1];
      if(cost>high)high=cost,best=k,owner=j,id0=i;
     }''', '''     if(tail.a==suffix.a&&tail.b==suffix.b){
      double cost=d+value[i][k+1];
      if(cost>tops[3].sc){
       int pos=3;
       while(pos>0&&cost>tops[pos-1].sc){tops[pos]=tops[pos-1];--pos;}
       tops[pos]={cost,k,j,i};
      }
     }''')
    s = rep(s, '''  if(best>=0){
   int ids[M];ids[best]=id0;ix=owner;for(int k=best-1;k>=0;k--){auto z=route[k][ix];ids[k]=z.job;ix=z.father;}
   auto p=s.p;
   int a=rev?r-pi[best+1]:l;
   for(int k=0;k<=best;k++){
    auto&z=job[ids[rev?best-k:k]];
    for(int j=z.at;j<z.to;j++)p[a++]=s.p[j];
   }
   if(!validOrder(p))return;
   if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s);
  }''', '''  for(int ci=0;ci<4;ci++){
   if(tops[ci].k<0)break;
   int best=tops[ci].k,owner=tops[ci].ow,id0=tops[ci].id;
   int ids[M];ids[best]=id0;ix=owner;for(int k=best-1;k>=0;k--){auto z=route[k][ix];ids[k]=z.job;ix=z.father;}
   auto p=s.p;
   int a=rev?r-pi[best+1]:l;
   for(int k=0;k<=best;k++){
    auto&z=job[ids[rev?best-k:k]];
    for(int j=z.at;j<z.to;j++)p[a++]=s.p[j];
   }
   if(validOrder(p)&&fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12){s.init(p);offerBest(s);break;}
  }''')
    # ExactWindowDP binary search + MAX_ST=48000
    s = rep(s, 'constexpr int HSIZE=1<<17,MAX_ST=24000;', 'constexpr int HSIZE=1<<18,MAX_ST=48000;')
    s = rep(s, 'int h=int((key*0x9e3779b97f4a7c15ULL)>>(64-17));', 'int h=int((key*0x9e3779b97f4a7c15ULL)>>(64-18));')
    s = rep(s, ''' double price=1.0;
 for(int it=0;it<5&&elapsed()<deadline;++it){
  double slope=1.0/max(1.0,Qsum+(BEST.p.empty()?s.G:BEST.G));
  auto p=solveLinear(slope,price);
  if(p.empty())break;
  ll c=fullCost(p);
  double prevBest=BEST_F;
  considerRoute(s,p);
  if(c>B)price=min(1e6,price*2.5+0.5);
  else if(price>1.0)price=max(1.0,0.5*(1.0+price));
  else if(it>=1&&fabs(BEST_F-prevBest)<1e-12)break;
 }''', ''' double price=1.0,loP=1.0,hiP=-1.0;
 for(int it=0;it<8&&elapsed()<deadline;++it){
  double slope=1.0/max(1.0,Qsum+(BEST.p.empty()?s.G:BEST.G));
  auto p=solveLinear(slope,price);
  if(p.empty())break;
  ll c=fullCost(p);
  double prevBest=BEST_F;
  considerRoute(s,p);
  if(c>B){
   loP=price;
   price=(hiP>0)?0.5*(loP+hiP):min(1e6,price*2.5+0.5);
  }else{
   if(price<=1.0+1e-9){if(it>=1&&fabs(BEST_F-prevBest)<1e-12)break;continue;}
   hiP=price;
   price=0.5*(loP+hiP);
  }
 }''')
    return s

build_exe('w5_c6', add_mirror_coal_fix(add_coal_chain(BASE_SRC, cap=6)))
build_exe('w5_c10', add_coal_braid_pivot(add_mirror_coal_fix(add_coal_chain(BASE_SRC, cap=10))))
build_exe('w5_c8all', add_coal_braid_pivot(add_mirror_coal_fix(add_coal_chain(BASE_SRC, cap=10, span4=True))))
build_exe('w5_c10_sm', add_smarter_coalitions(add_coal_braid_pivot(add_mirror_coal_fix(add_coal_chain(BASE_SRC, cap=10)))))
build_exe('w5_c10_bd', add_minimal_costband_and_dp(add_coal_braid_pivot(add_mirror_coal_fix(add_coal_chain(BASE_SRC, cap=10)))))
print("All 5 Wave-5 prototypes built!")
