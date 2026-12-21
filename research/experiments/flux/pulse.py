from pathlib import Path
d=Path(__file__).parent
s=(d/'shared.inc').read_text()
s=s.replace(' int recentC[32];',''' // Proposal scores include the true bill of crossing the intervening jobs
 // with either endpoint. Refresh small portions of the list incrementally.
 struct Pair{int j,dir;};
 Pair ranked[2][M][24];
 int period=integer("PERIOD",8),rows=integer("ROWS",12);
 int warm=0;
 void update(int side,int u){
  double key[24];int size=0;
  for(int rank=0;rank<nearList.cnt[side][u];rank++){
   int other=nearList.cand[side][u][rank];
   int a0=side?other:u,b0=side?u:other;
   int i=loc[a0],j=loc[b0],prev=at(j-1),next=at(i+1);
   int x=i+(i<j),y=j-(i<j);
   I dt=token[j]-token[i+1],dp=price[j]-price[i+1];
   double cb=inv*(len[b0]*dp-pin[b0]*dt)/unit;
   double ca=inv*(pin[a0]*dt-len[a0]*dp)/unit;
   double placeA=.04*min(15,max({0,low[a0]-y,y-high[a0]}))+.8*clamp(ca,-.3,1.);
   double placeB=.04*min(15,max({0,low[b0]-x,x-high[b0]}))+.8*clamp(cb,-.3,1.);
   double v=utility[a0][b0]-.55*(nearList.row[a0]+nearList.col[b0])-.85*min(placeA,placeB);
   v-=.30*(utility[a0][next]+utility[prev][b0]-nearList.row[prev]-nearList.col[next]);
   v-=.001*abs(i-j)+2*(i+1==j)+.006*rank;
   int pos=size++;
   while(pos&&key[pos-1]<v){key[pos]=key[pos-1];ranked[side][u][pos]=ranked[side][u][pos-1];pos--;}
   key[pos]=v;ranked[side][u][pos]={other,placeB<=placeA};
  }
 }
 int recentC[32];''')
s=s.replace('  int v;\n  if(!side','  int v;int dir=d>>50&1;\n  if(!side')
s=s.replace('   v=nearList.cand[side][u][rank];','''   if(period&&int(d>>36&15)<period){
    Pair r=ranked[side][u][rank];v=r.j;
    if(d>>56&3)dir=r.dir;
   }else v=nearList.cand[side][u][rank];''')
s=s.replace('bool right=d&2048;', 'bool right=dir;')
s=s.replace('  double acceptance=', '''  if(period)for(int i=0;i<n;i++)for(int j=0;j<2;j++)update(j,i);
  double acceptance=''')
s=s.replace('   if(!(checks&7))weak();', '''   if(!(checks&7))weak();
   if(period)for(int j=0;j<rows;j++){
    update(warm/n,warm%n);if(++warm==2*n)warm=0;
   }''')
s=s.replace('  int t=', '  int t=')
s=s.replace('double skip=intensity<1?baseI:0.;','double skip=intensity<1?baseI:realvar("TOP",0);')
s=s.replace('  double release=', '  double release=')
s=s.replace('  int checks=0,distance','  int checks=0,distance')
s=s.replace('   fee=threat*(.4+f*f*f*6.6);','   fee=threat*(.4+f*f*f*6.6);')
(d/'pulse.inc').write_text(s)
s=(d/'global2.inc').read_text()
s=s.replace('model.solve(h,&anchor,.14+.28*dice.u(),.45+.48*dice.u(),false);','''model.solve(h,&anchor,.15+.28*dice.u(),.85+.12*dice.u(),false);
   auto guide=planOf(anchor);
   for(int v=0;v<n;v++)h.rank[v]=(h.rank[v]+12*guide.rank[v])/13;''')
s=s.replace('  double duration=realvar("CHILD",.056);','  double duration=realvar("CHILD",.064);')
s=s.replace('auto u=engine.search(p,h.next,min(stop,t+duration),.65);','''auto u=engine.search(p,h.next,min(stop,t+duration),.65);
   if(!winner.empty()&&children%4==2&&sec()+.023<stop){
    auto focused=engine.search(winner,planOf(winner).next,min(stop,sec()+.022),.64);
    add(focused);
   }''')
(d/'global3.inc').write_text(s)
s=(d/'shared.cpp').read_text().replace('shared.inc','pulse.inc').replace('global2.inc','global3.inc')
(d/'pulse.cpp').write_text(s)
