with open('research/experiments/v29/v29_e4.cpp') as f:
    e4 = f.read()

# Add multi-start SA for 15 < N < 50 (instead of 1 frozen pass from 0 to 0.962*TL)
old_small_sa = '   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);'
new_small_sa = '''   if(N<50){
    double endSmall=TL*0.955;
    int restarts=N<=25?4:6;
    double slice=(endSmall-elapsed())/restarts;
    for(int rs=0;rs<restarts&&elapsed()<endSmall;++rs){
     State st=cur;
     if(rs>0){
      const auto&sp=seeds[rs%seeds.size()].second;
      if(validOrder(sp)&&fullCost(sp)<=B)st.init(sp);
      else if(!BEST.p.empty())st=BEST;
     }
     anneal(st,rng,min(endSmall,elapsed()+slice),.7);
    }
   }else anneal(cur,rng,TL*cutoff,.7);'''
assert old_small_sa in e4

# v29_b: e4 + multi-start N<50
v29_b = e4.replace(old_small_sa, new_small_sa, 1)
with open('research/experiments/v29/v29_b.cpp', 'w') as f:
    f.write(v29_b)

# v29_a: v29_b + closed-loop 2-link closing cuts in chainStep (nextK=50)
old_cs_gen = '''    bool side=t&1;int rnd=t/(2*span);int cLen=min(8,side?coalFwd[s.p[j]]:coalBwd[s.p[i-1]]);int len=rnd==0?1:(cLen>1?cLen:2);
    int a=min(i,j),b=max(i,j),k;
    if(i>j)k=side?min(b-1,a+len):max(a+1,b-len);
    else k=side?min(N,b+len):max(0,a-len);
    if(k==a||k==b)continue;'''
new_cs_gen = '''    bool side=t&1;int rnd=t/(2*span);
    int a=min(i,j),b=max(i,j),k=-1;
    if(rnd<2){
     int cLen=min(8,side?coalFwd[s.p[j]]:coalBwd[s.p[i-1]]);
     int len=rnd==0?1:(cLen>1?cLen:2);
     if(i>j)k=side?min(b-1,a+len):max(a+1,b-len);
     else k=side?min(N,b+len):max(0,a-len);
    }else{
     if(side){
      int y=j?s.p[j-1]:-1;
      if(y>=0&&PREFN[y]>0)k=s.pos[PREF[y*24]&65535];
     }else{
      int x=i<N?s.p[i]:-1;
      if(x>=0&&nr[x]>0)k=s.pos[invQ[x][0]]+1;
     }
     if(k<0||k>N||!((i<j)?(k<i||k>j):(k>j&&k<i)))continue;
    }
    if(k==a||k==b)continue;'''
assert old_cs_gen in v29_b
v29_a = v29_b.replace(old_cs_gen, new_cs_gen, 1).replace('nextK=40;stepK=5;', 'nextK=50;stepK=5;', 1)
with open('research/experiments/v29/v29_a.cpp', 'w') as f:
    f.write(v29_a)

# v29_c: v29_a but with 2-link closing cuts tried BEFORE len=coal when depth==0 (closing step!)
# and nextK=40 at depth>0, nextK=50 at depth==0
old_trials = '  int trials=span?nextK:0;'
new_trials = '  int trials=span?(depth==0?50:40):0;'
assert old_trials in v29_a
v29_c = v29_a.replace(old_trials, new_trials, 1)
with open('research/experiments/v29/v29_c.cpp', 'w') as f:
    f.write(v29_c)

print("Built v29_a, v29_b, v29_c")
