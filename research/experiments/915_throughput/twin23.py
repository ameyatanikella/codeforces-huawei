from pathlib import Path
s=Path('hyb3b.cpp').read_text()
s=s.replace('if(tr==8){if(!nh)break;', 'if(tr==8){eval(lam,gr);if(!nh)break;').replace('  eval(lam,gr);return err;', '  return err;')
s=s.replace('static double KMX=.3;', '''static int twin=atoi(envs("TUNE","1"));
static double KMX=.3;''')
s=s.replace('bm.stop=pass?stop:0;', 'bm.stop=pass?stop:0;').replace('pass?30000:100','pass?12000:100').replace('max(3000.,left','max(1100.,left')
s=s.replace('LX\nint main()', '''// Reversing time and exchanging prices with lengths preserves every pair's cost.
static void backwards(){
 swap(O,PIN);swap(succ,pred);
 for(int i=0;i<N;i++){
  swap(lo[i],hi[i]);lo[i]=N-1-lo[i];hi[i]=N-1-hi[i];
  for(int j=0;j<i;j++)swap(SR[i*N+j],SR[j*N+i]);
 }
}
static bool pairBeam(State&cur,double tl){
 State first=cur;
 bool ok=build(cur,tl*(twin==1?.275:.37));
 if(!ok||gd.K>152||elapsed()>tl*.48)return ok;
 double start=elapsed();
 backwards();
 reverse(first.p.begin(),first.p.end());first.init(first.p);
 State hold=BEST;double f=BEST_F;BEST_F=-1e20;
 bm.freeRoute.clear();bm.route.clear();bm.freeBest=bm.best=-1;gd.mu=1;gd.t0=0;bm.rw=1e-9;bm.rs=0;
 build(first,tl*(twin==1?.55:.74));
 backwards();BEST=hold;BEST_F=f;WARM=.5;
 reverse(first.p.begin(),first.p.end());first.init(first.p);
 if(validOrder(first.p)&&first.cost<=B){
  offerBest(first);
  cur=BEST;
  initQ(6);
  net.n=2;
  copy_n(first.p.data(),N,net.p[0]);copy_n(hold.p.data(),N,net.p[1]);
  net.solve(cur,tl*.78);net.n=0;cur=BEST;
 }
 return true;
}
LX
int main()''')
assert 'static bool pairBeam' in s
s=s.replace('!build(cur,TL*.5)','!pairBeam(cur,TL)')
Path('twin23.cpp').write_text(s)
