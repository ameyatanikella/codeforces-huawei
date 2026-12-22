"""Construct variants from the readable v36d. Run from the project root."""
from pathlib import Path
import sys, re, hashlib

here = Path(__file__).resolve().parent
root = here.parents[2]
dest = root / 'bin/v38_reconnect'
dest.mkdir(exist_ok=True)
sys.path.insert(0,str(here.parent/'v36'))
from packseq import solve
src = (root/'research/sources/former_names/solver_v36d.cpp').read_text()
assert hashlib.sha256(src.encode()).hexdigest()=='0c065bd478d8da04511645666fa23359eb93c29f8b98739abc60022727194e54'
def rep(a,b):
    global src
    assert src.count(a)==1, a
    src=src.replace(a,b)

def cuts():
    rep('static int16_t merit[505][505];','')
    rep('static inline bool quick(', 'static int16_t merit[505][505];\nstatic inline bool quick(')
    rep("static inline bool quick(",'''// For each endpoint, suggest a block length whose removal leaves a good
// outside join. Add back the price of the released end and penalize
// distance. These hints can age. All actual moves use the current order.
static int backLen[505],frontLen[505];
static double closeScale;
static void openings(const State&s){
 const auto*p=s.p.data();
 for(int i=0;i<N;i++){
  int u=p[i],f=i?p[i-1]:N,t=i+1<N?p[i+1]:N;
  int l=2,r=2;
  double left=-1e20,right=-1e20;
  for(int k=2;k<=10;k++){
   if(i>=k){
    int a=p[i-k],b=p[i-k+1];
    double v=merit[a][t]-merit[a][b]+bid[b]*closeScale-680*k;
    if(v>left)left=v,l=k;
   }
   if(i+k<N){
    int a=p[i+k-1],b=p[i+k];
    double v=merit[f][b]-merit[a][b]+res[a]*closeScale-680*k;
    if(v>right)right=v,r=k;
   }
  }
  backLen[u]=l;frontLen[u]=r;
 }
}
static inline bool quick(''')
    rep(' edgeScale*=INV_B;', ' closeScale=edgeScale;edgeScale*=INV_B;')
    rep('    if((iters&8191)==0)updateCoalitions(s,rng);','''    if((iters&8191)==0)updateCoalitions(s,rng);
    if(!(iters&16383))openings(s);''')
    rep('   int k0=i>j?max(a+1,b-gap):max(0,a-gap),k1=i>j?min(b-1,a+gap):min(N,b+gap);','''   int l=gap,r=gap;
   if(gap>1&&((tick+g)&3)<MIX){
    l=backLen[xi];r=frontLen[yj];
   }
   int k0=i>j?max(a+1,b-l):max(0,a-l),k1=i>j?min(b-1,a+r):min(N,b+r);''')
    rep(' if(int((r>>43)&7)<coalP)gap=side?coalFwd[v]:coalBwd[u];',''' if(int((r>>43)&7)<coalP)gap=side?coalFwd[v]:coalBwd[u];
 else if((int)(r>>32&7)<MAIN)gap=side?frontLen[v]:backLen[u];''')
    rep(' int mn=i<j?', ''' if((int)(a>>32&7)<FAN)gap=side?frontLen[v]:backLen[u];
 int mn=i<j?''')
def merge():
    rep(' static Pivot dual;', """ // Try the most recent prefix sets while the walk can still build on a gain.
 double nextMerge=.54;
 static Pivot dual;""")
    rep('   if(mainPass&&shortlist)net.save(s,frac);',"""   if(mainPass&&shortlist)net.save(s,frac);
   if(mainPass&&shortlist&&frac>=nextMerge&&frac<.975&&!BEST.p.empty()){
    nextMerge+=.1;
    State b=BEST;
    double f=BEST_F;
    net.solve(b,deadline,max(0,net.n-640));
    if(BEST_F>f+1e-12){
     s=BEST;
     if(soft){
      // The incumbent is legal. No prefix charge survives this replacement.
      win.total=0;
      win.init(s);
     }
    }
   }""")
    rep(' void solve(State&s,double stop){',' void solve(State&s,double stop,int offset=0){')
    rep('copy_n(s.p.data(),N,p[n]);int r=n+1;', 'copy_n(s.p.data(),N,p[n]);int r=n+1-offset;')
    rep('int v=p[j][k];bits[j]', 'int v=p[j+offset][k];bits[j]')
    rep('if(t==by[n]){','if(t==by[r-1]){')
def relaxed():
    merge()
    rep('static bool validOrder(const vector<int>&p){','static bool validOrder(const vector<int>&p,int slack=0){')
    rep('pos[u]<lo[u]||pos[u]>hi[u]', 'pos[u]+slack<lo[u]||pos[u]>hi[u]+slack')
    rep(' void solve(State&s,double stop,int offset=0){',''' void solve(State&s,double stop,int offset=0,WindowPenalty*win=nullptr,double price=1.,double pressure=0.){
  // A merged prefix and the unchanged suffix are charged at their
  // actual positions, with the same prices as the current trajectory.
  auto charge=[&](int u,int k){
   return win?pressure*win->multiplier[u]*WindowPenalty::distance(u,k):0.;
  };
  int slack=win?8:0;''')
    rep('carry+=w(prior,ref)-s.PO[k]*PIN[ref]*INV_B;', 'carry+=w(prior,ref)-s.PO[k]*PIN[ref]*INV_B*price-charge(ref,k);')
    rep('||lo[z]>k||hi[z]<k)', '||lo[z]>k+slack||hi[z]<k-slack)')
    rep('val-=from.tokens*PIN[z]*INV_B;', 'val-=from.tokens*PIN[z]*INV_B*price+charge(z,k);')
    rep('  if(validOrder(ans)&&fullCost(ans)<=B&&scoreF(ans)>s.F()+1e-12)s.init(ans),offerBest(s);','''  if(!validOrder(ans,slack)||fullCost(ans)>B)return;
  if(!win){
   if(scoreF(ans)>s.F()+1e-12)s.init(ans),offerBest(s);
   return;
  }
  int penalty=0;
  for(int k=0;k<N;k++)penalty+=win->multiplier[ans[k]]*WindowPenalty::distance(ans[k],k);
  State trial;trial.init(ans);
  if(!penalty)offerBest(trial);
  if(trial.F()-s.F()>(price-1)*(trial.cost-s.cost)*INV_B+pressure*(penalty-win->total)+1e-12){
   s=std::move(trial);
   win->init(s);
   win->total=penalty;
   for(int k=0;k<N;k++)win->prefix[k+1]=win->prefix[k]+win->D[k];
  }''')
    i=src.index('   if(mainPass&&shortlist&&frac>=nextMerge')
    j=src.index('   if(N>=20&&(iters&16383)',i)
    rep(src[i:j],'''   if(soft&&frac>=nextMerge&&frac<.975){
    nextMerge+=.08;
    net.solve(s,deadline,max(0,net.n-512),&win,price,pressure);
   }
''')
    rep('double nextMerge=.54;', 'double nextMerge=.41;')
def weak():
    rep('''  uint32_t e=junction[x][y];
  double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001);''','''  double z=merit[x][y];''')
def active(flag):
    rep('static int16_t merit[505][505];','')
    params=''
    body=(here/'active.inc').read_text()
    for name,default in [('RATE','2'),('MASK','31')]:
        value=next((v.split('=')[1] for v in flag if v.startswith(name+'=')),None)
        if value:body=body.replace(name,value)
        else:params+=f'static const int {name}=atoi(envs("{name}","{default}"));\n'
    rep('static inline bool quick(', 'static int16_t merit[505][505];\n'+params+body+'static inline bool quick(')
    for c in 'ra':
        i=src.index(f' int u=int((uint64_t(uint32_t({c}))*N)>>32);',src.index('static inline bool quick('))
        j=src.index(' int x=s.pos[u],e=tableQ' if c=='r' else ' int i=s.pos[u]+1,e=tableQ',i)
        rep(src[i:j],f' int u=chooseTail({c});\n')
    rep('turn(s,w,h,p);return true;', 'turn(s,w,h,p);markJoin(s,h);return true;')
    rep('if(!m.type)turn(s,win,m,diff);else', 'if(!m.type){turn(s,win,m,diff);markJoin(s,m);}else')
def pace(flag):
    def get(key,default):
        x=next((v.split('=')[1] for v in flag if v.startswith(key+'=')),None)
        return x if x is not None else f'atof(envs("{key}","{default}"))'
    header='// Change in link turnover and agent travel relative to the current cooling schedule.\n'
    rep('struct Flow{',header+'struct Flow{')
    rep(' double turn=1.,nov=1.,response=1.,switched=-1.;',f' double turn=1.,nov=1.,response=1.,switched=-1.;\n double memory={get("MEM",".55")},travel={get("DISP",".82")};')
    rep('  response=exp(0.5625*movement);','  double novelty=clamp(nov-(.49-.46*fraction),-.45,.45);\n  response=exp(clamp(travel*movement+memory*novelty,-.6,.6));')
    rep('origin=.49;',f'origin={get("OPEN",".34")};')
    rep('if(switched<0&&fraction>=.18&&detect<0.07)','if(switched<0&&fraction<origin&&fraction>=.18&&detect<0.07)')
    rep('pivot=0.048;',f'pivot={get("GO",".018")};')
    rep('initprice=0.71,',f'initprice={get("COST",".65")},')
    rep('valuePrice=1.16;',f'valuePrice={get("VALUE",".98")};')
def stats():
    rep("static bool chainStep(", "static long calls=0,outerI=0,totalHits=0;\nstatic bool chainStep(")
    rep(" oldKey[depth]=", " ++calls;\n oldKey[depth]=")
    rep(" closeWindows();\n offerBest(s);", ''' outerI+=iters;totalHits+=accepted;
 closeWindows();
 offerBest(s);''')
    rep(" fputs(buf.c_str(),stdout);",''' fprintf(stderr,"stats %ld %ld %ld\\n",calls,outerI,totalHits);
 fputs(buf.c_str(),stdout);''')
def gen(spec):
    global src
    name,*args=spec.split(':')
    flag=set(args)
    if 'cut' in flag:
        cuts()
        for key in ['MIX','MAIN','FAN']:
            v=next((v.split('=')[1] for v in flag if v.startswith(key+'=')),None)
            if v=='0':
                src=re.sub(r'^.*?\b'+key+r'\)\{[^}]+\}\n|^.*?\b'+key+r'\).*\n','',src,flags=re.M)
            elif v is not None:src=src.replace(key,v)
            else:rep('static int backLen',f'static const int {key}=atoi(envs("{key}","0"));\nstatic int backLen')
        if 'MIX=0' in flag:
            # Leave the baseline repair path text unchanged when only the main loop uses the proposal.
            rep('   int l=gap,r=gap;\n','')
            rep('   int k0=i>j?max(a+1,b-l):max(0,a-l),k1=i>j?min(b-1,a+r):min(N,b+r);','   int k0=i>j?max(a+1,b-gap):max(0,a-gap),k1=i>j?min(b-1,a+gap):min(N,b+gap);')
    if 'active' in flag:active(flag)
    if 'weak' in flag:weak()
    if 'merge' in flag:merge()
    if 'relax' in flag:relaxed()
    if 'pace' in flag:pace(flag)
    if 'early' in flag:
        rep('origin=.49;', 'origin=.34;')
        rep('pivot=0.048;', 'pivot=.018;')
        rep('if(switched<0&&fraction>=.18&&detect<0.07)','if(switched<0&&fraction<origin&&fraction>=.18&&detect<0.07)')
    if 'conditional' in flag:
        rep('    if(BEST_F>f+1e-12){', '''    // Keep any better legal answer. Only restart from it if it
    // also beats the current walk under the current search prices.
    if(BEST_F>f+1e-12&&BEST_F-s.F()+pressure*win.total>(price-1)*(BEST.cost-s.cost)*INV_B){''')
    if 'mature' in flag:
        rep('double nextMerge=.54;', 'double nextMerge=.625;')
        rep('nextMerge+=.1;', 'nextMerge+=.085;')
        rep('net.n-640','net.n-960')
        rep('double cutoff=0.788;', 'double cutoff=.82;')
    if 'stats' in flag:stats()
    if 'schedule' in flag:
        rep(' double nextMerge=.41;', ' double nextMerge=atof(envs("BEGIN","0.41")),period=atof(envs("PERIOD","0.08"));int records=atoi(envs("WINDOW","512"));')
        rep('nextMerge+=.08;', 'nextMerge+=period;')
        rep('net.n-512','net.n-records')
        rep('double cutoff=0.788;', 'double cutoff=atof(envs("SHARE","0.788"));')
    for v in args:
        if v.startswith('SHARE='):rep('double cutoff=0.788;', 'double cutoff='+v.split('=')[1]+';')
        if v.startswith('WINDOW='):rep('net.n-512','net.n-'+v.split('=')[1])
        if v.startswith('PERIOD='):rep('nextMerge+=.08;', 'nextMerge+='+v.split('=')[1]+';')
        if v.startswith('BEGIN='):rep('double nextMerge=.41;', 'double nextMerge='+v.split('=')[1]+';')
    target=dest/(name+'.cpp')
    if 'direct' in flag:
        rep('  }else p[a+f++]=x;', '''  }else{
   // When visiting jobs backwards, the retained run ends at c.
   // Write it directly into its final slots, in reverse traversal order.
   p[right?a+f:c-1-f]=x;
   ++f;
  }''')
        rep('  reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);\n','')
    if 'guard' in flag:
        assert src.count('4.75/4.92')==2
        src=src.replace('4.75/4.92','4.75/4.82')
    if 'release' in flag:
        rep('Routing v36d.', 'Routing v38.')
        compact=solve(src,goal=64300)
        if 'direct' in flag:
            # Separate complete braces, avoiding line breaks inside short conditionals.
            k=compact.rindex('\n#define ')
            h,body=compact[:k],compact[k:].split('\n',2)
            prefix=h+'\n'+body[1]+'\n'
            tail=' '.join(body[2].splitlines())
            rows=[]
            while len(tail)>3400:
                k=tail.rfind('}',0,3400)+1
                while k and tail[k:].lstrip().startswith('else'):
                    k=tail.rfind('}',0,k-1)+1
                assert k
                rows.append(tail[:k])
                tail=tail[k:].lstrip()
            # GCC checks indentation on leading unbraced early returns.
            body='\n'.join(rows+[tail])+'\n'
            body=re.sub(r'^(\w+[^;{}\n]{0,90}\bZd;)(?=\w)',r'\1\n',body,flags=re.M)
            compact=prefix+body
        print('Size',len(compact.encode()),compact.count('\n'),len(compact.encode())+compact.count('\n'))
        assert len(compact.encode())+compact.count('\n')<=65536
        (dest/(name+'_readable.cpp')).write_text(src)
        target.write_text(compact)
    else:target.write_text(src)
if __name__=='__main__':
    old=src
    for spec in sys.argv[1:]:
        src=old
        gen(spec)
