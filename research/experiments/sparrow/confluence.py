from kagu import *
def combine(z,mode=None):
 live=mode is None
 def rep(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 h='static int invK,invQ[505][12],nr[505];'
 rep(h,'')
 if live:
  rep(' propagateWindows();',' propagateWindows();cfMode=atoi(envs("MODE","0"));')
  rep('purse.reset();closeWindows();','''fprintf(stderr,"confluence %ld %ld %lld %lld %lld %lld %lld %lld %lld %lld\\n",iters,accepted,cfFans,cfCuts,cfChecks,cfHit,cfChosen,cfPaid,cfDirect,cfBoth);purse.reset();closeWindows();''')
  head='static int cfMode,cfKind;static ll cfFans,cfCuts,cfChecks,cfHit,cfChosen,cfPaid,cfDirect,cfBoth;'
 else:head=f'static constexpr int cfMode={mode};'
 rep('static int multiK,nShift;',h+'\n'+head+'\nstatic int multiK,nShift;')
 mark='static inline bool fan('
 pos=z.index(mark);end=z.index('// For an attempted exchange',pos)
 old=z[pos:end];f=old
 def patch(a,t):
  nonlocal f
  assert f.count(a)==1,(a,f.count(a));f=f.replace(a,t)
 patch(' uint64_t a=r.next(),b=r.next();',''' uint64_t a=r.next(),b=r.next();
 COUNTS'''.replace('COUNTS','++cfFans;cfKind=0;' if live else ''))
 patch(' if(side?WindowPenalty::distance(v,i-(i>j))>8:WindowPenalty::distance(u,j-(i<=j))>8)return false;', ''' if(!(cfMode&8)&&(side?WindowPenalty::distance(v,i-(i>j))>8:WindowPenalty::distance(u,j-(i<=j))>8))return false;''')
 patch(' int kept=-1;', ''' int kept=-1;
 int start=cfMode&4?0:cfMode&16?1:cfMode&32?3:2;
 unsigned choice=unsigned(b>>48);''')
 patch('  if(w<mn||w>mx)break;', '''  bool hit=false,ask=(cfMode&3)&&t>=start&&t<start+2;
  if(ask){
   bool in=((t-start)^(choice>>15))&1;
   int target=-1;
   if(cfMode&1){
    if(in&&x!=N&&nr[x]){
     int idx=(cfMode&64)?0:((choice&255)*min(nr[x],6))>>8;
     target=s.pos[invQ[x][idx]]+1;
    }else if(!in&&y!=N&&PREFN[y]){
     int idx=(cfMode&64)?0:((choice>>8)*min(PREFN[y],6))>>8;
     int d=PREF[24*y+idx]&65535;
     if((cfMode&128)&&recent.count>=4){
      int x0=recent.next[y][((choice&255)*recent.count)>>8];
      if(x0>=0)d=x0;
     }
     target=s.pos[d];
    }
    hit=i<j?(target>=0&&(target<i||target>j)):(target>j&&target<i);
   }
   if(!hit&&(cfMode&2)){
    int span=cfMode&256?1:side?coalBwd[u]:coalFwd[v];
    span+=t-start;
    target=side?max(i<j?0:j+1,i-span):min(i<j?N:i-1,j+span);
    hit=i<j?(target<i||target>j):(target>j&&target<i);
   }
   if(hit)w=target;
  }
  if(!hit&&(w<mn||w>mx)){if(!(cfMode&3))break;b>>=12;continue;}
  if(cfMode&8){
   int next=i<j?(w>j?i:j):i+j-w;
   if(WindowPenalty::distance(u,next-1)>8||WindowPenalty::distance(v,next)>8){b>>=12;continue;}
  }
  COUNTS'''.replace('COUNTS','++cfCuts;cfHit+=hit;'if live else ''))
 if live:
  patch('  double coin=coins[b&4095]*th;', '''  if((cfMode&32768)&&!(cfCuts&255)){
   Move h;h.a=min({i,j,w});h.c=max({i,j,w})-1;h.b=i+j+w-h.a-h.c-1;
   if(h.a<0||h.c>=N||h.a>=h.b||h.b>h.c)abort();
   deltaBlock(s,h);
   if(h.dGi!=dg||h.dEi!=dr||h.dC!=(s.PO[w]-s.PO[i])*p-(s.PP[w]-s.PP[i])*q)abort();
   int next=i<j?(w>j?i:j):i+j-w;
   auto after=[&](int k){if(k<h.a||k>h.c)return s.p[k];int sep=h.a+h.c+1-h.b;return s.p[k+(k<sep?h.b-h.a:h.b-h.c-1)];};
   if(next<=0||next>=N||after(next-1)!=u||after(next)!=v)abort();
   ++cfChecks;
  }
  double coin=coins[b&4095]*th;''')
  patch('   best=z;carry=coin;', '   cfKind=hit;cfChosen++;cfPaid+=hit;best=z;carry=coin;')
  rep('  extension=recovery/invT;', '  cfKind=0;extension=recovery/invT;')
  rep('      tide.record(s);++accepted;', '      cfBoth+=cfKind;tide.record(s);++accepted;')
  rep('   tide.record(s);\n  }\n  else{', '   cfDirect+=cfKind;tide.record(s);\n  }\n  else{')
 rep(old,f)
 return z
if __name__=='__main__':
 z=combine(kagu());print('confluence',len(z))
 if 'inspect'not in os.environ:(b/'confluence.cpp').write_text(z)
