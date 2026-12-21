from pathlib import Path

b3 = Path('research/experiments/v30/v30_b3.cpp').read_text()

# Upgrade b3 with invSide[505][12] in rerankIn + symmetric incoming sampling in quick() -> c1
c1 = b3
# Forward declare invK, invQ, invSide, nr, invCand, nInvC before quick()
c1 = c1.replace(
    'static inline bool quick(',
    'static int invK,invQ[505][12],nr[505],invCand[505][24],nInvC[505];\nstatic uint8_t invSide[505][12];\nstatic inline bool quick(',
    1
)
c1 = c1.replace(
    'static int invK,invQ[505][12],nr[505],invCand[505][24],nInvC[505];\nstatic void prepareIncoming(){',
    'static void prepareIncoming(){',
    1
)
# Store invSide in rerankIn
old_ins = '''  int k=min(m,11);
  while(k&&key[k-1]<value){key[k]=key[k-1];row[k]=row[k-1];--k;}
  key[k]=value;row[k]=u;if(m<12)m++;'''
new_ins = '''  uint8_t sd=(penV<=penU)?2:1;
  int k=min(m,11);
  while(k&&key[k-1]<value){key[k]=key[k-1];row[k]=row[k-1];invSide[v][k]=invSide[v][k-1];--k;}
  key[k]=value;row[k]=u;invSide[v][k]=sd;if(m<12)m++;'''
assert old_ins in c1
c1 = c1.replace(old_ins, new_ins, 1)

# Symmetric incoming sampling in quick() WITH cost-optimal invSide hint!
old_q = ''' int x=s.pos[u],e=tableQ[u][(r>>35)&31];
 int v=e&65535;
 if(((r>>48)&3)==0&&recent.count>=4){
  v=recent.next[u][((r>>56)*recent.count)>>8];if(v<0)return false;
  e=v;
 }'''
new_q = ''' int x,v,e;
 if(((r>>46)&3)==0&&invK&&nr[u]){
  v=u;
  int h=slotsQ[min(12,nr[v])][(r>>35)&31];
  u=invQ[v][h];
  x=s.pos[u];e=(int(invSide[v][h])<<16)|v;
 }else{
  x=s.pos[u];e=tableQ[u][(r>>35)&31];
  v=e&65535;
  if(((r>>48)&3)==0&&recent.count>=4){
   v=recent.next[u][((r>>56)*recent.count)>>8];if(v<0)return false;
   e=v;
  }
 }'''
assert old_q in c1
c1 = c1.replace(old_q, new_q, 1)
Path('research/experiments/v30/v30_c1.cpp').write_text(c1)

# c2: c1 WITHOUT mid-SA splice (still keeps full-stash end splice + focused MAOM)
old_mid = '''   if(mainPass&&shortlist&&!midSpliced&&frac>=0.72&&ns>=4&&!BEST.p.empty()){
    midSpliced=true;
    double spStop=min(deadline,elapsed()+0.018);
    State cand=BEST;
    double b0=BEST_F;
    for(int j=0;j<min(ns,16)&&elapsed()<spStop;j++)
     splice(cand,stash[(ns-1-j)%64],spStop,153,1.);
    if(BEST_F>b0+1e-12){
     s=BEST;
     if(soft){win.init(s);win.total=0;fill_n(win.prefix,N+1,0);}
    }
   }'''
assert old_mid in c1
c2 = c1.replace(old_mid, '', 1)
Path('research/experiments/v30/v30_c2.cpp').write_text(c2)

# c3: c1 + symmetric incoming sampling ALSO in fan() (25% of fan proposals)
old_fan = ''' int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;
 if(!(a>>47&3)&&recent.count>=4){
  v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;
  e=v;
 }'''
new_fan = ''' int i,v,e;
 if(!(a>>45&3)&&invK&&nr[u]){
  v=u;
  int h=slotsQ[min(12,nr[v])][a>>35&31];
  u=invQ[v][h];
  i=s.pos[u]+1;e=(int(invSide[v][h])<<16)|v;
 }else{
  i=s.pos[u]+1;e=tableQ[u][a>>35&31];v=e&65535;
  if(!(a>>47&3)&&recent.count>=4){
   v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;
   e=v;
  }
 }'''
assert old_fan in c1
c3 = c1.replace(old_fan, new_fan, 1)
Path('research/experiments/v30/v30_c3.cpp').write_text(c3)

print("Built v30_c1, c2, c3")
