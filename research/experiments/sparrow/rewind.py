from workshop import *
def make(z,m=None):
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 live=m is None
 core=(d/'rewind.inc').read_text()
 if live:
  core=core.replace('TEST','ll tried=0,paths=0,wins=0,got=0,multi=0,records=0,checks=0,life=0;').replace('ATTEMPT','''++tried;
   if(mode&4096){
    int f[505]={};
    for(int i=0;i<=N;i++)if(temp[i]<0||temp[i]>N||f[temp[i]]++)abort();
    int row[505],changed[505]={};
    copy_n(succ0,N+1,row);
    for(int i=total-1;i>=total-age;i--){
     auto &c=ring[i%M];for(int j=0;j<c.n;j++){
      auto &a=c.a[j];if(row[a.u]!=a.x)abort();row[a.u]=a.old;
     }
    }
    int n=0;
    for(int i=total-age;i<total;i++){
     auto &c=ring[i%M];bool drop=i==total-age;
     for(int j=0;j<c.n;j++)drop|=changed[c.a[j].u];
     n+=drop;
     for(int j=0;j<c.n;j++){
      auto &a=c.a[j];
      if(drop)changed[a.u]=1;
      else {if(row[a.u]!=a.old)abort();row[a.u]=a.x;}
     }
    }
    if(n!=edits||!equal(row,row+N+1,temp))abort();
    ++checks;
   }''')
  core=core.replace('PATH','++paths;').replace('ADMIT','''++wins;
   records+=!pay&&h.F()>BEST_F;
   if(mode&4096){
    int val=0;
    for(int i=0;i<N;i++)val+=w.distance(i,h.pos[i])*w.multiplier[i];
    if(val!=pay||!pay&&!validOrder(h.p)||s.cost!=fullCost(s.p)||abs(quality-s.F())>1e-10)abort();
   }''').replace('TAKE','++got;multi+=edits>1;life+=age;')
  sub(' propagateWindows();',' propagateWindows();rewind0.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();',''' auto &rs=rewind0;
 fprintf(stderr,"rewind %ld %ld %lld %lld %lld %lld %lld %lld %lld %lld\\n",iters,accepted,rs.tried,rs.paths,rs.wins,rs.got,rs.multi,rs.records,rs.checks,rs.life);
 purse.reset();closeWindows();''')
 else:
  core=core.replace('int mode=0;',f'static constexpr int mode={m};')
  for k in ['TEST','ATTEMPT','PATH','ADMIT','TAKE']:core=core.replace(k,'')
 sub('static void anneal(',core+'\nstatic void anneal(')
 sub(' for(;;iters++){',''' long wasAccepted=-1;
 bool previousMirror=mirrored;
 for(;;iters++){''')
 sub('  extension=recovery/invT;', '''  if((rewind0.mode&1)&&soft&&fraction>=(rewind0.mode&1024?.28:rewind0.mode&2048?.75:.51)){
   bool reset=wasAccepted<0||mirrored!=previousMirror;
   if(reset||wasAccepted!=accepted||!(iters&255)){
    rewind0.save(s);
    if(reset){rewind0.total=0;previousMirror=mirrored;}
    else if(rewind0.take(s,win,iters,invT,price,pressure))++accepted;
    wasAccepted=accepted;
   }
  }
  extension=recovery/invT;''')
 return z
if __name__=='__main__':save('rewind_lab',safe(make(dunlin())))
