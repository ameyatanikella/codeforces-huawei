"""Attach a suggested pair of rotation direction and length to each shortlisted join."""
from segments import *
def add(s):
 s=sub(s,'static int oldP=2,GAP=6,coalP=3;',r'''static int oldP=2,GAP=6,coalP=3;
struct Plan48{
 int pct=atoi(envs("PCT48","5")),len=atoi(envs("LEN48","9")),rows=atoi(envs("ROWS48","6"));
 double fee=atof(envs("FEE48",".17")),protect=atof(envs("KEEP48",".22"));
 int choose(const State&s,int u,int v,double price){
  int i=s.pos[u]+1,j=s.pos[v];
  if(i==j||i==j+1)return 0;
  int x=i<N?s.p[i]:N,y=j?s.p[j-1]:N;
  double best=-1e15,scale=.001+38*s.invQG;
  ll o=s.PO[j]-s.PO[i],p=s.PP[j]-s.PP[i];
  int hint=0;
  for(int side=0;side<2;side++){
   int l=i<j?(side?N-j:i):i-j-1;
   int kept=side?coalFwd[v]:coalBwd[u],miss=0;
   for(int a=1;a<=min(l,len);a++){
    int k=side?j+a:i-a;
    int f=k?s.p[k-1]:N,t=k<N?s.p[k]:N;
    int z=side?f:t;
    int target=side?(i<j?i+a-1:i-1):(i<j?j-a:j);
    int b=WindowPenalty::distance(z,target);
    if(i<j&&b>8)break;
    miss=max(miss,b);
    int c=side?(i<j?i:i-a):(i<j?j-1:j+a-1);
    int w=WindowPenalty::distance(side?v:u,c);
    if(w>8)continue;
    uint32_t q=junction[y][t]+junction[f][x],lost=junction[f][t];
    int dg=int(q&524287)-int(lost&524287),de=int(q>>19)-int(lost>>19);
    ll bill=(s.PO[k]-s.PO[i])*p-(s.PP[k]-s.PP[i])*o;
    double gain=dg*.001*s.invQG-de*.000002-bill*INV_B*price;
    gain+=scale*(protect*(kept==a)-fee*min(10,max(w,miss)));
    if(gain>best)best=gain,hint=2*a+side;
   }
  }
  return hint;
 }
 void update(const State&s,int u,unsigned sh,double price){
  int h[25]={},n=min(int(sh),PREFN[u]);
  for(int a=0;a<min(rows,n);a++)h[a]=choose(s,u,PREF[24*u+a]&65535,price);
  for(int i=0;i<32;i++)tableQ[u][i]|=h[slotsQ[n][i]]<<18;
 }
} plan48;''')
 s=sub(s,'fillQ(u,shortlist);fillQ((u+1)%N,shortlist);','fillQ(u,shortlist);fillQ((u+1)%N,shortlist);\n     plan48.update(s,u,shortlist,price);plan48.update(s,(u+1)%N,shortlist,price);')
 s=sub(s,'bool(e>>17):bool(r>>42&1);','bool(e>>17&1):bool(r>>42&1);\n int hint=int(r>>32&7)<plan48.pct?e>>18:0;if(hint)side=hint&1;')
 s=sub(s,' if(int((r>>43)&7)<coalP)gap=', ' if(hint)gap=hint>>1;else if(int((r>>43)&7)<coalP)gap=')
 s=sub(s,'bool(e>>17):bool(a>>42&1);','bool(e>>17&1):bool(a>>42&1);\n int hint=int(a>>32&7)<plan48.pct?e>>18:0;if(hint)side=hint&1;')
 s=sub(s,' int gap=int(a>>43&7)<coalP?', ' int gap=hint?hint>>1:int(a>>43&7)<coalP?')
 return s
if __name__=='__main__':write('pairs',counts(add(batch(base()))))

def frozen(label,pct=5,length=9,n=6,fee='.17',keep='.22',together=False):
 s=batch(base())
 if together:
  s=plan(s)
  i=s.index(' double rate=atof(envs("LOSS48"')
  j=s.index(' double dp[506];',i)
  s=s[:i]+' static constexpr double rate=.48,heat=.115,join=.11,win=.06;\n static constexpr int width=10;\n'+s[j:]
 s=add(s)
 i=s.index(' int pct=atoi(envs("PCT48"')
 j=s.index(' int choose(',i)
 s=s[:i]+f' static constexpr int pct={pct},len={length},rows={n};\n static constexpr double fee={fee},protect={keep};\n'+s[j:]
 s=s.replace('Routing v38.','Routing v48.')
 (d/(label+'.diff')).write_text(''.join(difflib.unified_diff(base().splitlines(True),s.splitlines(True),fromfile='solver_v38_original.cpp',tofile='solver_v48.cpp')))
 release(label,s,extra='Plan48 plan48 target hint protect Parts48 parts48 noise absSum force slack lanes zeros'.split())
 write(label+'_stats',counts(s))
if __name__=='__main__' and len(sys.argv)>1:frozen(*sys.argv[1:])
