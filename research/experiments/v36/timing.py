add('struct RNG{','''struct Probe{
 using clock=chrono::steady_clock;
 static long long total[40],count[40],cnt[40];
 static int online;
 int k;bool chosen;
 clock::time_point t;
 Probe(int k,int scale):k(k),chosen(online&&!(++cnt[k]&(scale-1))){
  if(chosen)t=clock::now();
 }
 ~Probe(){if(chosen)total[k]+=chrono::duration_cast<chrono::nanoseconds>(clock::now()-t).count(),count[k]++;}
 static void finish(long it,long accepted){
  fprintf(stderr,"TIMING %ld %ld\\n",it,accepted);
  for(int k=0;k<40;k++)if(count[k])
   fprintf(stderr,"%d %lld %lld %lld\\n",k,total[k],count[k],cnt[k]);
 }
};
long long Probe::total[40],Probe::count[40],Probe::cnt[40];int Probe::online;''')
tasks=[
 ('static bool propose(',32),('static inline bool quick(',128),('static inline bool fan(',64),
 ('static inline bool braid(',64),('static inline bool four(',32),('static bool heatBath(',4),
 ('static inline double deltaF(',128),('static inline bool precedenceBlock(',32),
 ('static inline void applyMove(',32),('static inline void applyBlock(',32),
 ('static bool chainStep(',16),(' void update(const State&s,const Move&m,int diff)',32),
 ('template<class Reject>int delta(',64),('static void rerank(',8),('static void pairCuts(',8),
 ('static void updateCoalitions(',2),('static void refreshBad(',2),('static bool lift(',4),
 ('static void offerBest(',8),(' void rebuild(int a,int c)',32)]
for i,(fn,scale)in enumerate(tasks):
 a=s.index(fn); p=s.index('{',a)+1
 t=f'Probe timerX({i},{scale});'
 if i==10:t='Probe timerX(depth==prevDepth?10:20,16);'
 s=s[:p]+t+s[p:]
rep(' double fraction=0;', ' int stage=0;Probe::online=1;double fraction=0;')
rep('   if(N>=20&&(iters&16383)==0){','''   if(frac>.25*(stage+1)){
    Probe::finish(iters,accepted);
    stage++;
   }
   if(N>=20&&(iters&16383)==0){''')
rep(' BADN=0;\n}', ' Probe::finish(iters,accepted);Probe::online=0;BADN=0;\n}')
