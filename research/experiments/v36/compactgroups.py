add('// A beam over arbitrary ordered','''struct Survival{
 int seen=0,n[505],last[505],live[505];
 void update(const State&s){
  ++seen;
  for(int k=0;k<N;k++){
   int u=s.p[k],v=s.at(k+1);
   if(n[u]&&last[u]==v)n[u]++;
   else n[u]=1,last[u]=v;
  }
 }
 double strength(int a,int b)const{
  return n[a]&&last[a]==b?min(1.,double(n[a])/max(seen,1)):0.;
 }
} memory0;''')
# Drop the structure ahead of the primary search rather than after.
ix=s.index('struct Survival');iy=s.index('// A beam over arbitrary ordered',ix)
mem=s[ix:iy];s=s[:ix]+s[iy:]
add('static void anneal',mem)
add('   if(N>=20&&(iters&16383)==0){', '''   if(mainPass&&shortlist&&frac>=.08+memory0.seen*.15)memory0.update(s);''')
add(' int generation=0,tab[H]', ''' double freeze=atof(envs("LOCK",".8")),wobble=atof(envs("FUZZ",".32")),mix=atof(envs("STAY","1.15")),portion=atof(envs("QUOTA",".51")),chance=atof(envs("DO","1")),grip=atof(envs("GRIP","1"));
 int style=atoi(envs("STAT","0")),maxRun=atoi(envs("RUN","7"));
 int brk[505]={};ll length=0,objects=0,spans=0;
 pair<int,int> select(const State&s,RNG&rng){
  double vals[505],temp[505];int cuts[505],cnt=0;
  double unit=.001+38*min(.01,s.invQG);
  double fuzz=unit*wobble*(.5+rng.uni());
  int last=N-1;
  cuts[cnt++]=0;
  bool use=rng.uni()<chance;
  if(use)for(int i=0;i<last;i++){
   int a=s.p[i],b=s.p[i+1];
   double sc=sv(a,b)*s.invQG-.002*rv(a,b);
   double life=memory0.strength(a,b);
   if(style==1)life=life>=1;
   if(style==2)life=(recent.count>0?trust[a]/16.:life);
   if(style==3)life=life*life;
   vals[i]=temp[i]=sc-grip*(res[a]+bid[b])+unit*mix*life+fuzz*shock[rng.next()&65535];
  }
  int bound=min(last-1,max(0,int(last*(1-portion))));
  if(use)nth_element(temp,temp+bound,temp+last);
  double lock=freeze*(.65+.65*rng.uni());
  int run=1;
  for(int i=0;i<last;i++){
   bool hold=use&&run<maxRun&&vals[i]>=temp[bound]&&rng.uni()<lock;
   brk[i]=!hold;
   if(!hold)cuts[cnt++]=i+1,run=1;else ++run;
  }
  cuts[cnt]=N;
  int a=min({126,cnt,span/2+rng.range(span)});
  int j=rng.range(cnt-a+1);
  if(rng.range(5)==0)j=rng.range(2)?0:cnt-a;
  length+=cuts[j+a]-cuts[j];objects+=a;spans++;
  return {cuts[j],cuts[j+a]};
 }''')
cut('   while(j<r&&j-i<group', '   Job&z=job[m++];', '   while(j<r&&!brk[j-1])++j;\n')
rep('  double f=tilt;int m=0;', '  int m=0;')
cut('   int a=min({126,N,span/2+rng.range(span)});','   scan(s,rng,l,l+a,', '''   auto [l,r]=select(s,rng);int a=r-l;
''') if 'll old=won;\n   scan' not in s else cut('   int a=min({126,N,span/2+rng.range(span)});','   ll old=won;', '''   auto [l,r]=select(s,rng);int a=r-l;
''')
rep('  static Band w;w.apply(st,rng,t+TL);' if '  static Band w;w.apply(st,rng,t+TL);'in s else '   static Band w;w.apply(st,rng,t+TL);','''  if(getenv("HISTORY")){
   FILE*ss=fopen(getenv("HISTORY"),"r");int dx;double ts;char word[32];
   while(fscanf(ss,"%30s%d%lf",word,&dx,&ts)==3){
    vector<int>p(N);for(int&i:p){if(fscanf(ss,"%d",&i)!=1)return 2;--i;}
    State snap;snap.init(p);memory0.update(snap);
   }
   fclose(ss);
  }
  static Band w;w.apply(st,rng,t+TL);''')
s=s.replace('w.calls,w.visits,w.checked,w.joined,w.won','w.calls,w.objects,w.length,w.joined,w.won').replace('w.calls,w.matches,w.strict,w.edits,w.won','w.calls,w.objects,w.length,w.edits,w.won')
