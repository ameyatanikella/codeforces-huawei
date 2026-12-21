"""Use sampled positions as available next pieces. The real objective is unchanged."""
def slotguide(seats=True,guide=True,near=0,second=False):
    if not (seats or guide):return
    add(" void solve(State&s,double stop){", """ float byArc[505][505]={},bySlot[505][505]={};
 void frequencies(){
  if(!n)return;
  for(int i=0;i<n;i++)for(int j=0;j<N;j++){
   int a=p[i][j];
   if(j)byArc[p[i][j-1]][a]++;
   bySlot[j][a]++;
  }
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){
   byArc[i][j]=.053*log1p(byArc[i][j]*200./n);
   bySlot[i][j]=.037*log1p(bySlot[i][j]*180./n);
  }
 }""")
    if "    static Band w;double now=BEST_F;" in s:
        add("    static Band w;double now=BEST_F;","    if(net.n)net.frequencies();")
    else:
        add("    static Band w;\n    w.apply(cur,rng,TL*.98);","    if(net.n)net.frequencies();")
    if guide:
        add('     if(fit<floor&&n>width/2&&h!=0)continue;', '''     int from=job[v].last,to=z.from;
     fit+=net.bySlot[rev?r-1-at:l+at][to]+(rev?net.byArc[to][from]:net.byArc[from][to]);''')
    if seats:
        add(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',' Mask seats[505];')
        add('  Line*x=front,*y=after;', '''  // Mark historical starts of complete pieces. Slots only add candidates.
  fill_n(seats,r-l,Mask{});
  for(int i=0;i<m;++i){
   auto &z=job[i];
   for(int t=max(0,z.early);t<=min(r-l-z.len,z.late);t++){
    int h=rev?r-1-t:l+t;
    bool use=abs(t-pi[i])<=1;
    for(int k=max(0,h-NEAR);!use&&k<=min(N-1,h+NEAR);k++)use=net.bySlot[k][z.from]>=.054;
    if(use)seats[t].mark(i);
   }
  }'''.replace('NEAR',str(near)))
        other="|Mask{heads.a<<1,(heads.b<<1)|(heads.a>>63)}" if second else ""
        add("    if(expires==at)choices={},choices.mark(w);", "    choices=choices|((seats[at]"+other+")&a);")
        # The old buffer was bounded by degree and the cap on runs.
        # With a start table we can expand all 126 pieces.
        global_resize()
def global_resize():
    global s
    assert 'K=24' in s and 'W=1024,K=24' in s
    rep('W=1024,K=24','W=256,K=24')
    assert s.count('W*(K+8)')==2
    s=s.replace('W*(K+8)','W*M')
