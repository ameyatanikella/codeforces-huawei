// Keep one discounted adjacency while the break migrates across the permutation.
// All states maintain exact token, gain and risk totals. True score closes the break.
static long hops=0, excursions=0, wins=0;
static void excursion(State &s, WindowPenalty &win, RNG &rng, unsigned shortlist,
                      double invT, double price, bool soft, double pressure,
                      int length, double cut, double temp, int restore) {
   int u=BADA[rng.range(BADN)];
   int j=s.pos[u]; if(j+1>=N)return;
   auto weight=[&](int a,int b){return sv(a,b)*s.invQG-.002*rv(a,b);};
   double init=s.F()-(price-1)*s.cost*INV_B-pressure*win.total;
   double best=init, value=init;
   static State keep;
   static WindowPenalty keepWin;
   if(restore){keep=s;keepWin=win;}
   int done=0;
   excursions++;
   int block=-1;
   for(int it=0;it<length;it++){
     int x=s.pos[u],v;
     int q=min((int)shortlist,PREFN[u]);
     uint64_t r=rng.next();
     if(!q)break;
     if(recent.count>=4 && (r&15)<4)v=recent.next[u][rng.range(recent.count)];
     else if((r&15)==4)v=rng.range(N);
     else v=PREF[u*24+rng.range(1+rng.range(q))];
     if(v<0||v==u||v==block)continue;
     int y=s.pos[v];if(y==x+1)continue;
     int len=1+int(((r>>32)*6)>>32);
     Move m;
     if(x<y){
        if(r&128){m.a=x+1;m.b=y;m.c=min(y+len-1,N-1);}
        else{m.a=max(0,x-len+1);m.b=x+1;m.c=y-1;}
     }else{m.a=y;m.b=(r&128)?min(x,y+len):max(y+1,x-len+1);m.c=x;}
     deltaBlock(s,m);
     // A,B,C are the old cut tails. New joins are A->B+, B->C+, C->A+.
     int A=s.at(m.a-1),B1=s.p[m.b-1],C=s.p[m.c],old=s.p[x+1];
     int a=s.p[m.a],b=s.p[m.b],c=s.at(m.c+1);
     int x1=(A==u?B1:A),y1=(A==u?c:b);
     int x2=(C==u?B1:C),y2=(C==u?c:a);
     double w1=x1<0||y1<0?1.e8:weight(x1,y1);
     double w2=y2<0?1.e8:weight(x2,y2);
     int next=w1<w2?x1:x2;
     if(min(w1,w2)>1.e7)continue;
     double d=deltaF(s,m,1,price);
     double z=d+cut*(weight(u,old)-min(w1,w2));
     double coin=rng.uni();
     int prev=soft?win.before(m):0,dw=0;
     if(coin>=fastAccept((z+pressure*prev)*(invT/temp)))continue;
     if(soft){
       dw=win.delta(s,m,prev);
       if(dw==WindowPenalty::forbidden||coin>=fastAccept((z-pressure*dw)*(invT/temp)))continue;
       if(!precedenceBlock(s,m))continue;
     }else if(!feasibleBlock(s,m))continue;
     int newBlock=s.at(s.pos[next]+1);
     applyMove(s,m);
     if(soft)win.update(s,dw);
     if(!win.total)offerBest(s);
     value+=d-pressure*dw;done++;
     if(value>best){
       best=value;
       if(restore){keep=s;keepWin=win;}
     }
     u=next;block=newBlock;
   }
   hops+=done;
   if(best>init+1.e-10)wins++;
   if(restore && (restore==1 || (value<init && rng.uni()>fastAccept((value-init)*invT)))){
     s=keep;win=keepWin;
   }
}
