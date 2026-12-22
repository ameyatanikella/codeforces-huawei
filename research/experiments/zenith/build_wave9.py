import subprocess
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor

base = Path('research/sources/former_names/solver_spinnaker.cpp').read_text()
ckey = '#else\nstatic double elapsed(){\n'
assert base.count(ckey) == 1
base_cpu = base.replace(ckey, ckey + ' return double(clock()-CPU_START)/CLOCKS_PER_SEC;\n', 1)

def must_rep(s, old, new, lbl=''):
    c = s.count(old)
    assert c == 1, f"{lbl}: expected 1 occurrence of {old[:70]!r}, found {c}"
    return s.replace(old, new, 1)

def apply_decouple(s):
    s = must_rep(s,
        ' double reflect=.45;',
        ' double reflect=.45,burden=0.0,phase=0.0;', 'dec_decl')
    s = must_rep(s,
        '   double frac=(t-start)*invDur;fraction=frac;',
        '''   double elapsedFrac=(t-start)*invDur;
   double frac=elapsedFrac,winFrac=elapsedFrac;
   if(shortlist&&!win.freeAll){
    double desired=elapsedFrac+0.36*elapsedFrac*(1.0-elapsedFrac);
    if(soft&&!(iters&8191)){
     burden+=0.14*(win.total/double(N)-burden);
     double relative=burden/(0.002+2.3*exp(-8.0*desired));
     double lead=clamp(0.044*log(0.2+relative),-0.05,0.1);
     phase+=0.09*(lead-phase);
    }
    double taper=min(1.0,(1.0-elapsedFrac)*6.0);
    winFrac=clamp(desired+phase*taper,elapsedFrac,1.0);
    double w=clamp(phase/0.04,0.0,1.0);
    frac=elapsedFrac+w*(winFrac-elapsedFrac);
   }
   fraction=frac;''', 'dec_frac')
    s = must_rep(s,
        '    double u=frac/stopsoft;',
        '    double u=winFrac/stopsoft;', 'dec_win')
    return s

def apply_band_bn(s):
    # Idea 2: Exact dC tracking inside Band::scan + save improved Band route into net
    s = must_rep(s,
        ' struct Line{\n  Mask rem,due;int tm,last;unsigned hash;double value;\n };',
        ' struct Line{\n  Mask rem,due;int tm,last;unsigned hash;double value;ll dC;\n };', 'bd_line')
    s = must_rep(s,
        ' struct Ed{double raw,f;unsigned code;int src;short job;};',
        ' struct Ed{double raw,f;unsigned code;int src;short job;ll dC;};', 'bd_ed')
    s = must_rep(s,
        '  x[0]={prefix(m),prefix(m),0,m,0,0};',
        '  x[0]={prefix(m),prefix(m),0,m,0,0,0};', 'bd_x0')
    s = must_rep(s,
        '  int n=1,best=-1,ix=0;double high=1.e-12,low=-1.;int owner=0,id0=-1;',
        '  int n=1,best=-1,ix=0;double high=1.e-12,highInfeas=1.e-12,low=-1.;int owner=0,id0=-1;', 'bd_hi')
    s = must_rep(s,
        '''     double d=t.value+value[v][i]-C*inv;
     Mask tail=a;tail.del(i);
     if(tail.a==suffix.a&&tail.b==suffix.b){
      double cost=d+value[i][k+1];
      if(cost>high)high=cost,best=k,owner=j,id0=i;
     }''',
        '''     ll ndC=t.dC+C;
     double d=t.value+value[v][i]-C*inv;
     Mask tail=a;tail.del(i);
     if(tail.a==suffix.a&&tail.b==suffix.b){
      double costScore=d+value[i][k+1];
      if(s.cost+ndC<=B){
       if(costScore>high)high=costScore,best=k,owner=j,id0=i;
      }else if(costScore>highInfeas){
       highInfeas=costScore;
      }
     }''', 'bd_chk')
    s = must_rep(s,
        '     pool[e]={d,fit,h,j,(short)i};',
        '     pool[e]={d,fit,h,j,(short)i,ndC};', 'bd_pool')
    s = must_rep(s,
        '    t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;',
        '    t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;t.dC=c.dC;', 'bd_copy')
    s = must_rep(s,
        '''   if(!validOrder(p))return;
   if(fullCost(p)>B)costPrice=min(32.,costPrice*1.35);
   else{
    costPrice=max(1.,costPrice*.91);
    if(scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s);
   }
  }''',
        '''   if(!validOrder(p))return;
   if(fullCost(p)>B)costPrice=min(32.,costPrice*1.35);
   else{
    costPrice=max(1.,costPrice*.91);
    if(scoreF(p)>s.F()+1.e-12){
     s.init(p);offerBest(s);
     if(net.n<Trellis::M-1)copy_n(s.p.data(),N,net.p[net.n++]);
    }
   }
  }else if(highInfeas>1.e-12){
   costPrice=min(32.,costPrice*1.35);
  }''', 'bd_fin')

    # Idea 3a: Populate pairCuts at end of mirror() and at SA start
    s = must_rep(s,
        ' refreshValues(s);refreshBad(s);\n}',
        ' for(int u=0;u<N;++u)pairCuts(s,u);\n refreshValues(s);refreshBad(s);\n}', 'bn_pc_mir')
    s = must_rep(s,
        ' if(shortlist)initQ(shortlist);',
        ' if(shortlist){initQ(shortlist);for(int u=0;u<N;++u)pairCuts(s,u);}', 'bn_pc_init')

    # Idea 3b: Trellis::K = 24576 + stronger over-budget retry (price < 15.0, price * 2.2)
    s = must_rep(s,
        'static constexpr int M=3841,H=8192,K=12288,J=4096;',
        'static constexpr int M=3841,H=8192,K=24576,J=4096;', 'bn_trel_k')
    s = must_rep(s,
        'else if(price<2.5&&elapsed()<stop)solve(s,stop,offset,price==1.?1.5:2.5);',
        'else if(price<15.0&&elapsed()<stop)solve(s,stop,offset,price*2.2);', 'bn_trel_p')

    # Idea 3c: Exact DP Lagrangian [loP, hiP] bracketing in exactBitmaskDP and exactWindowDP (+ maxC <= 26!)
    s = must_rep(s,
        ''' double price=1.0;
 for(int iter=0;iter<5&&elapsed()<deadline;++iter){
  double slope=1.0/max(1.0,Qsum+(BEST.p.empty()?s.G:BEST.G));
  auto p=solveLinear(slope,price);
  if(p.empty())break;
  ll c=fullCost(p);
  considerRoute(s,p);
  if(c>B)price=min(1e6,price*2.5+0.5);
  else if(price>1.0)price=max(1.0,0.5*(1.0+price));
 }''',
        ''' double loP=1.0,hiP=-1.0,price=1.0;
 for(int iter=0;iter<10&&elapsed()<deadline;++iter){
  double slope=1.0/max(1.0,Qsum+(BEST.p.empty()?s.G:BEST.G));
  auto p=solveLinear(slope,price);
  if(p.empty())break;
  ll c=fullCost(p);
  double prevBest=BEST_F;
  considerRoute(s,p);
  if(c>B){loP=price;price=hiP<0?min(1e6,price*2.5+0.5):0.5*(loP+hiP);}
  else if(price<=1.0+1e-9){if(iter>=1&&fabs(BEST_F-prevBest)<1e-12)break;}
  else{hiP=price;price=0.5*(loP+hiP);if(hiP-loP<1e-3*max(1.0,loP))break;}
 }''', 'bn_ebm_bs')
    s = must_rep(s, 'if(maxC>20)return;', 'if(maxC>26)return;', 'bn_ew_maxc')
    s = must_rep(s, 'int szK=(int)C[k].size(),nextBit[22];', 'int szK=(int)C[k].size(),nextBit[28];', 'bn_ew_nb')
    s = must_rep(s,
        ''' double price=1.0;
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
 }''',
        ''' double loP=1.0,hiP=-1.0,price=1.0;
 for(int it=0;it<10&&elapsed()<deadline;++it){
  double slope=1.0/max(1.0,Qsum+(BEST.p.empty()?s.G:BEST.G));
  auto p=solveLinear(slope,price);
  if(p.empty())break;
  ll c=fullCost(p);
  double prevBest=BEST_F;
  considerRoute(s,p);
  if(c>B){loP=price;price=hiP<0?min(1e6,price*2.5+0.5):0.5*(loP+hiP);}
  else if(price<=1.0+1e-9){if(it>=1&&fabs(BEST_F-prevBest)<1e-12)break;}
  else{hiP=price;price=0.5*(loP+hiP);if(hiP-loP<1e-3*max(1.0,loP))break;}
 }''', 'bn_ew_bs')
    return s

def apply_fan_topback(s):
    # Wave 8 winners: fan recent.alternative + agreeing-path gap, and chainStep top-down retriesLeft=2
    s = must_rep(s,
        ''' int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;
 if(int(a>>46&7)<oldP&&recent.count>=4){
  v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;
  e=v;
 }''',
        ''' int id=0,i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;
 if(int(a>>46&7)<oldP&&recent.count>=4){
  id=((a>>56)*recent.count)>>8;
  v=recent.next[u][id];
  if(v<0||s.at(i)==v){
   id=recent.alternative(u,id,(a>>4)&255);v=recent.next[u][id];
   if(v<0)return false;
  }
  e=v;
 }''', 'ft_fan1')
    s = must_rep(s,
        ' int gap=int(a>>43&7)<coalP?(side?coalFwd[v]:coalBwd[u]):1+int(((a>>50)*nShift)>>14);',
        ''' int gap=int(a>>43&7)<coalP?(side?coalFwd[v]:coalBwd[u]):1+int(((a>>50)*nShift)>>14);
 if(!(e>>16)&&int(a>>46&7)<oldP&&recent.count>=4){
  int ref=id;gap=1;
  if(side){while(j+gap<N&&recent.next[s.p[j+gap-1]][ref]==s.p[j+gap])++gap;}
  else{while(i-1>=gap&&recent.next[s.p[i-1-gap]][ref]==s.p[i-gap])++gap;}
 }''', 'ft_fan2')
    s = must_rep(s,
        '''static bool retried;
static bool chainStep(State&s,WindowPenalty&w,const Move&m,double room,double price,double pressure,int depth){
 if(depth==prevDepth)retried=false;''',
        '''static int retriesLeft;
static bool chainStep(State&s,WindowPenalty&w,const Move&m,double room,double price,double pressure,int depth){
 if(depth==prevDepth)retriesLeft=2;''', 'ft_tb1')
    s = must_rep(s,
        '  const bool branch=depth&&!retried;',
        '  const bool branch=depth>=prevDepth-1&&depth>0&&retriesLeft>0;', 'ft_tb2')
    s = must_rep(s,
        '''   if(backup.b&&!retried){
    retried=true;
    if(chainStep(s,w,backup,credit,price,pressure,depth-1))return true;
   }''',
        '''   if(backup.b&&retriesLeft>0){
    --retriesLeft;
    if(chainStep(s,w,backup,credit,price,pressure,depth-1))return true;
   }''', 'ft_tb3')
    return s

def apply_undertow(s):
    # Undertow guided excursions (short persistent-edge penalty waves, exact restore)
    s = must_rep(s,
        'static double BEST_F=-numeric_limits<double>::infinity();\nstatic void offerBest(const State&s){',
        'static double BEST_F=-numeric_limits<double>::infinity();\nstatic bool altered;\nstatic void offerBest(const State&s){\n if(altered)return;', 'ut_off')
    s = must_rep(s,
        ' constexpr double sens=.92,goalTune=1.1,startLag=.28;',
        ''' double wave=.34,wake=0;
 int pairA[505],pairB[505],paid[505],np=0;
 auto clearWave=[&](){
  if(!altered)return;
  for(int i=0;i<np;i++){
   int a=pairA[i],b=pairB[i];
   SR[a*N+b]-=unsigned(paid[i])<<17;
   junction[a][b]-=unsigned(paid[i])<<19;
  }
  altered=false;np=0;
  fullGEi(s.p,s.Gi,s.Ei);s.syncGE();
  if(!win.total)offerBest(s);
 };
 constexpr double sens=.92,goalTune=1.1,startLag=.28;''', 'ut_decl')
    s = must_rep(s,
        '   if(soft&&frac>=reflect&&frac<.956&&!(iters&16383)){',
        '''   if(altered&&(frac>=wake||frac>=reflect||frac>=nextMerge||frac>=.965))clearWave();
   if(soft&&!altered&&frac>=wave&&frac<.925&&frac+.01<reflect&&frac+.009<nextMerge){
    wave=frac+.036;wake=frac+.007;
    int amount=clamp(int(1.8e6/invT),60,520);
    for(int k=1;k<N;k++){
     int a=s.p[k-1],b=s.p[k];
     if(trust[a]<8||pivotRng.range(10))continue;
     double loss=res[a]+bid[b]-sv(a,b)*s.invQG+.002*rv(a,b);
     if(loss<-.55*scal)continue;
     pairA[np]=a;pairB[np]=b;paid[np++]=amount;
     SR[a*N+b]+=unsigned(amount)<<17;
     junction[a][b]+=unsigned(amount)<<19;
    }
    altered=true;fullGEi(s.p,s.Gi,s.Ei);s.syncGE();
   }
   if(soft&&frac>=reflect&&frac<.956&&!(iters&16383)){''', 'ut_step')
    s = must_rep(s, ' closeWindows();', ' clearWave();closeWindows();', 'ut_end')
    return s

variants = {
    's9_decouple': apply_decouple(base_cpu),
    's9_band_bn': apply_band_bn(base_cpu),
    's9_under': apply_undertow(base_cpu),
    's9_combo_u': apply_band_bn(apply_decouple(base_cpu)),
    's9_combo_all': apply_fan_topback(apply_band_bn(apply_decouple(base_cpu))),
    's9_combo_ut': apply_undertow(apply_fan_topback(apply_band_bn(apply_decouple(base_cpu)))),
}

outd = Path('bin/zenith/w9'); outd.mkdir(parents=True, exist_ok=True)
def build_one(kv):
    k, code = kv
    cpp = outd / f'{k}.cpp'
    exe = Path('bin/zenith') / k
    cpp.write_text(code)
    subprocess.run(['g++', '-O3', '-march=native', '-std=c++23', '-Wall', '-Wno-unused-function', '-Wno-unused-variable',
                    str(cpp), '-o', str(exe)], check=True)
    return k

with ThreadPoolExecutor(max_workers=4) as ex:
    built = list(ex.map(build_one, variants.items()))
print("Compiled:", built)

smoke = [next(Path('bin/cf_local/cases/s1217a').glob(f'{p}_s00_*.in')) for p in ['p03', 'p06', 'p07', 'p10', 'p13', 'p23']]
for k in built:
    for f in smoke:
        outp = outd / f'{k}_{f.stem}.out'
        with f.open() as inp, outp.open('w') as out:
            subprocess.run([f'bin/zenith/{k}'], stdin=inp, stdout=out,
                           env={'ROUTE_TL': '0.35', 'ROUTE_RNG': '12345'}, check=True)
        sc = subprocess.check_output(['bin/zenith/scorer', str(f), str(outp)], text=True).splitlines()
        assert sc[0] == 'valid: yes', f"SMOKE FAIL {k} on {f.name}: {sc}"

# Check peak RSS on N=497 for s9_combo_all (Trellis::K=24576)
r = subprocess.run(['/usr/bin/time', '-l', 'bin/zenith/s9_combo_all'],
                   stdin=smoke[0].open(), stdout=subprocess.DEVNULL, stderr=subprocess.PIPE,
                   env={'ROUTE_TL': '0.5', 'ROUTE_RNG': '12345'}, text=True, check=True)
for ln in r.stderr.splitlines():
    if 'maximum resident' in ln.lower():
        mb = int(ln.strip().split()[0]) / (1024 * 1024)
        print(f"Peak RSS (s9_combo_all, K=24576, N=497): {mb:.1f} MB (limit 256 MB)")
print("All 36 smoke tests PASSED (valid: yes)!")
