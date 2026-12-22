from pathlib import Path
d=Path('research/experiments/relay')
s=(d/'phase4.cpp').read_text()
s=s.replace('int pairs[1024][1024];','int checkpoints=0,returns=0;')
a=s.index('   // Differences involving');b=s.index('\n  }\n }\n void save',a)
s=s[:a]+'''   U omitted=U(4095)<<(12*(u%3));
   tag[u]=(U(u)<<55)|(noise&((1ULL<<55)-1)&~omitted);'''+s[b:]
s=s.replace(' void solve(double stop){',' void solve(double stop,int length=0){')
s=s.replace('  bool bridge=knob("GAPS",0)>0;','  int first=max(0,count-(length?length:count));')
s=s.replace('  int num=count+1;fill_n(active,num,Path{0,0,-1});','  int num=count+1;fill(active+first,active+num,Path{0,0,-1});')
s=s.replace('   for(int i=0;i<num;i++){','   for(int i=first;i<num;i++){')
s=s.replace('   for(int skip=1;skip<=1+int(bridge&&k>=2);skip++){','   {\n    constexpr int skip=1;')
s=s.replace('for(int j=0;j<(skip==1?2:3);j++){','for(int j=0;j<3;j++){')
a=s.index('       if(j&&((h&4095U)');b=s.index('\n      }\n     }\n    }\n   }\n   steps+',a)
s=s[:a]+'''       int x=h>>55;
       if(x>0&&x<=n&&x%3==j&&tag[x]==h&&v.sum==old.sum+x)visit(q,x,0);'''+s[b:]
s=s.replace('  for(int k=1;k<=n;k++){\n   if(elapsed()>=stop)break;', '  int level=0;\n  for(int k=1;k<=n;k++){\n   if((k&7)==1&&elapsed()>=stop)break;level=k;')
s=s.replace('if(trace)fprintf(stderr,"dp ', 'if(trace)fprintf(stderr,"level %d %s ',1)
s=s.replace('elapsed()-t0,count,hits,two,steps,points(answer.score)-points(baseline)','level,length?"part":"dp",elapsed()-t0,count,hits,two,steps,points(answer.score)-points(baseline)')
s=s.replace('} library;', ''' void checkpoint(double stop,double price,double charge,int length,int policy){
  double f=answer.score;
  solve(stop,length);++checkpoints;
  double available=answer.score-logScore(route.g,route.r,route.bill)+(route.bill-answer.bill)*(price-mu)+route.debt*charge;
  if(available>0&&(policy==2||answer.score>f+1e-5)){
   route.init(answer);++returns;
  }
 }
} library;''')
s=s.replace(' int cross=knob("X",18);exchangeK=knob("XK",4);',''' int cross=knob("X",7);exchangeK=knob("XK",2);
 int epochs=knob("EPOCH",4),policy=knob("POLICY",1),batch=knob("BATCH",700);
 double next=knob("FIRST",.64),jump=(.99-next)/max(epochs,1);''')
s=s.replace('  library.push(f);','''  library.push(f);
  if(epochs>0&&f>=next){
   library.checkpoint(min(stop,elapsed()+span*.025),price,fee,batch,policy);
   --epochs;next+=jump;
  }''')
s=s.replace('  if(trace)fprintf(stderr,"swaps','  if(trace)fprintf(stderr,"swaps')
s=s.replace(' if(trace)fprintf(stderr,"swaps %.0f ",swaps);',' if(trace)fprintf(stderr,"swaps %.0f resets %d ",swaps,library.returns);')
s=s.replace('"WALK",.94','"WALK",.927')
(d/'phase5.cpp').write_text(s)
Path('research/sources/former_names/solver_relay.cpp').write_text(s)
