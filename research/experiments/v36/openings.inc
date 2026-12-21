 int policy=atoi(envs("POLICY","6"));
 double thresh=atof(envs("MINF",".054"));
 int stay=atoi(envs("STAY","1")),around=atoi(envs("AROUND","0"));
 Mask seats[505],invPrefs[M];
 void options(int l,int r,bool rev){
  if(policy&1)fill_n(invPrefs,units+1,Mask{});
  if(policy&1)for(int i=0;i<units;i++){
   auto z=job[i].pref;
   while(z)invPrefs[z.pop()].mark(i);
  }
  if(!(policy&2))return;
  fill_n(seats,r-l,Mask{});
  for(int i=0;i<units;i++){
   auto&b=job[i];
   for(int t=max(0,b.early);t<=min(r-l-b.len,b.late);t++){
    int base=rev?r-1-t:l+t;
    bool ok=abs(t-pi[i])<=stay;
    for(int k=max(0,base-around);!ok&&k<=min(N-1,base+around);k++)ok=net.bySlot[k][b.from]>=thresh;
    if(ok)seats[t].mark(i);
   }
  }
 }
 inline Mask expand(Mask a,Mask h,Mask choices,int at,int v)const{
  auto right=[](Mask p)->Mask{return{p.a<<1,(p.b<<1)|(p.a>>63)};};
  auto left=[](Mask p)->Mask{return{(p.a>>1)|(p.b<<63),p.b>>1};};
  if(policy&128)return a;
  if(policy&1)choices=choices|invPrefs[v];
  if(policy&2)choices=choices|seats[at];
  if(policy&4)choices=choices|right(h);
  if(policy&8)choices=choices|right(right(h));
  if(policy&16)choices=choices|left(left(h))|left(h);
  if(policy&32)choices=choices|right(right(right(h)))|right(right(right(right(h))));
  if(policy&64)choices=choices|left(left(left(h)))|left(left(left(left(h))));
  return choices&a;
 }
