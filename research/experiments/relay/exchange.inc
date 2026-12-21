 double swaps;int exchangeK;
 // Interchange the outer pieces in [a,b),[b,c),[c,d).
 bool exchange(){
  int u=menu.nweak&&dice.pick(4)==0?menu.weak[dice.pick(menu.nweak)]:1+dice.pick(n);
  auto &row=menu.choice[u];if(!row.cnt)return false;
  int i=route.pos[u]+1,j=route.pos[row.v[dice.pick(1+dice.pick(min(11,row.cnt)))]&1023];
  if(i>j)swap(i,j);
  if(j-i<2)return false;
  auto arc=[&](int x,int y){return edge[route.left(x)][route.id[y]];};
  double coin=temperature*exponential[dice.bits()&4095];
  auto raw=arc(i,j)+arc(j,i),old=arc(i,i)+arc(j,j);
  bool dir=dice.bits()&1;
  for(int t=0;t<exchangeK;t++){
   int len=1+dice.pick(min(6,j-i-1)),len2=(dice.bits()&1)?len:1+dice.pick(5);
   int a=i-(dir?len:0),b=a+len,c=j-(dir?len2:0),d=c+len2;
   dir=!dir;
   if(a<0||b>=c||d>n)continue;
   int x=dir?b:a,y=dir?d:c;
   auto add=raw+arc(x,y)+arc(y,x),rem=old+arc(x,x)+arc(y,y);
   I dc=(route.tokens[d]-route.tokens[b])*(route.rates[c]-route.rates[a])-(route.tokens[c]-route.tokens[a])*(route.rates[d]-route.rates[b]);
   Change h={a,b,d,benefit(add)-benefit(rem),risk(add)-risk(rem),0,dc};
   int penalty=-route.refund(a,d);
   if(coin+route.upper(h,price)<=fee*penalty)continue;
   double room=coin+route.delta(h,price);
   auto shift=[&](int l,int r,int step){
    if(!step){penalty+=route.refund(l,r);return true;}
    for(int k=l;k<r;k++){
     int z=max(route.early[k]-step,route.due[k]+step);
     if(z>0){
      penalty+=route.load[route.id[k]]*z;
      if(z>dist||penalty*fee>=room)return false;
     }
    }
    return true;
   };
   if(!shift(a,b,d-b)||!shift(c,d,a-c)||!shift(b,c,len2-len)||room<=penalty*fee)continue;
   bool legal=true;
   for(int z=a;z<b;z++)for(int v:job[route.id[z]].after)if(route.pos[v]<d&&route.pos[v]>=b)legal=false;
   for(int z=c;z<d;z++)for(int v:job[route.id[z]].before)if(route.pos[v]>=b&&route.pos[v]<c)legal=false;
   if(!legal)continue;
   int tmp[M],*q=route.id;
   copy(q+a,q+b,tmp);copy(q+c,q+d,tmp+len);
   memmove(q+a+len2,q+b,(c-b)*sizeof(int));
   copy(tmp,tmp+len,q+d-len);copy(tmp+len,tmp+len+len2,q+a);
   for(int k=a;k<d;k++)route.sync(k);
   for(int k=d+1;k<=n;k++)route.pref[k]+=penalty;
   route.bill+=dc;route.r+=h.dr;route.g+=h.dg;route.debt+=penalty;route.prices();
   if(check)route.verify();
   swaps++;return true;
  }
  return false;
 }
