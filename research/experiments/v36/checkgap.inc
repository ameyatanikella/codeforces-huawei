int main(){
 T_START=chrono::steady_clock::now();
 long long checks=0,ways=0,legal=0,better=0;
 using Half=Band::Half;using Mask=Band::Mask;using Seal=Band::Seal;
 for(int test=0;test<1550;test++){
  int n=test<1500?7+randomBits.range(19):145+randomBits.range(80);
  auto s=generateCase(n,test,test%3==1);
  int l=randomBits.range(2),r=n-randomBits.range(2);
  for(int i=l;i<r;i++)beam.brk[i]=(randomBits.range(4)<2);
  for(int i=l;i<min(r,l+4);i++)beam.brk[i]=1;
  for(int i=l+4,c=4;i<r;i++)if(c>=124)beam.brk[i]=0;else c+=beam.brk[i];
  beam.prepare(s,randomBits,l,r,false);
  int m=beam.units;
  vector<int> perm(m);iota(perm.begin(),perm.end(),0);
  auto expand=[&](vector<int> ids){
   vector<int> v=s.p;int t=l;
   for(int i:ids)for(int j=beam.job[i].at;j<beam.job[i].to;++j)v[t++]=s.p[j];
   return v;
  };
  for(int k=0;k<10;k++){
   int i=randomBits.range(m),j=randomBits.range(m);
   swap(perm[i],perm[j]);
   if(!validOrder(expand(perm)))swap(perm[i],perm[j]);
  }
  for(int dir=0;dir<2;dir++){
   if(dir)reverse(perm.begin(),perm.end());
   vector<int> seq=perm;if(dir)for(int&v:seq)v=m-1-v;
   for(int miss=0;miss<=min(5,m-2);miss++){
    int left=1+randomBits.range(m-1-miss),right=m-miss-left;
    auto construct=[&](bool way,int n,bool save){
     beam.prepare(s,randomBits,l,r,way);
     Half h{};h.tail=beam.job[m].last;
     for(int i=0;i<n;i++){
      int ix=save?m-1-seq[m-1-i]:seq[i];
      auto&z=beam.job[ix];
      h.raw+=beam.arcD(h.tail,z.from,way)-double(h.volume)*z.p*INV_B;
      h.tail=z.last;h.volume+=z.o;
      h.taken.mark(m-1-ix);
      h.back={0,(short)ix};
      if(save)beam.dictionary[i][0]=h;
      else beam.route[i][0]=h.back;
     }
     return h;
    };
    auto saved=construct(!dir,right,true);
    auto active=construct(dir,left,false);
    Mask missing{};int at=0,chain[6];
    for(int i=0;i<left;i++)at+=beam.job[seq[i]].len;
    for(int i=0;i<miss;i++)missing.mark(seq[left+i]);
    beam.baseD=0;
    for(int i=0;i<=m;i++){
     beam.baseD+=beam.arcD(beam.job[i?i-1:m].last,beam.job[i].from,dir);
     if(i<m)beam.baseD-=double(beam.po[i])*beam.job[i].p*INV_B;
    }
    Seal win={-1.e12,-1,0,0,0,{}};
    ll was=beam.complete;
    beam.close(left-1,active,0,saved,0,miss,missing,at,active.tail,active.volume,active.raw,dir,chain,win);
    assert(win.n>=0);
    int result[128];beam.reconstructD(win,m,result);
    vector<int> take(result,result+m);
    if(dir){for(int&v:take)v=m-1-v;reverse(take.begin(),take.end());}
    beam.prepare(s,randomBits,l,r,false);
    auto got=expand(take);assert(validOrder(got));
    double opt=-1.e30;
    auto rest=perm;
    auto a=rest.begin()+left,b=a+miss;
    sort(a,b);
    int ok=0;
    do{
     ++ways;
     auto path=rest;if(dir)reverse(path.begin(),path.end());
     auto q=expand(path);
     if(!validOrder(q))continue;
     opt=max(opt,tangent(s,q));++ok;++legal;
    }while(next_permutation(a,b));
    assert(ok&&beam.complete-was==ok);
    assert(abs(tangent(s,got)-opt)<1.e-10);
    assert(abs(opt-beam.unit*win.value)<1.e-10);
    better+=opt>1.e-12;
    checks++;
   }
  }
 }
 printf("bridge exact checks %lld enumerated %lld legal %lld improved %lld\n",checks,ways,legal,better);
}
