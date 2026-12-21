exec(open("adjusted.py").read())
add('static inline bool quick', '''static int knobs=atoi(envs("CODE","7"));
// A separate request list tracks changes of the outgoing decision.
struct Changed{
 int slot[505]={},items[505][16],len=0;
 void save(const State&s){
  for(int i=0;i<N;i++){
   int u=s.p[i],v=s.at(i+1),&z=slot[u];
   if(!len)fill_n(items[u],16,v);
   else if(items[u][(z-1)&15]!=v)items[u][z++&15]=v;
  }
  len++;
 }
} changed;
''')
for var in ('r','a'):
 orig=f"recent.next[u][(({var}>>56)*recent.count)>>8]" if var=='r' else 'recent.next[u][(a>>56)*recent.count>>8]'
 rep('  v='+orig+''';if(v<0)return false;
  e=v;''',f'''  int y=(knobs&1)&&(({var}>>10&7)<6)?changed.items[u][{var}>>5&15]:{orig};
  if(!(knobs&1)){{if(y<0)return false;e=v=y;}}
  else if(y>=0&&s.pos[y]!=s.pos[u]+1)e=v=y;''')
add('     if((iters&131071)==0){\n      recent.save(peak);','     if((knobs&1)&&!(iters&16383))changed.save(s);')
rep('oldP=4;GAP=6;','oldP=(knobs&1)?3:4;GAP=6;')
add(' int hist[505];',''' uint64_t stamp[505]={};''')
add('    if(ema<0)ema=ratio;', '''    if((knobs&2)&&shortlist&&mainPass){
     uint64_t hash=0;int m=0;
     for(int i=0;i<N;i++){
      hash^=net.key[s.p[i]];
      m+=hash!=stamp[i];stamp[i]=hash;
     }
     double expect=N*min(1.1,-expm1(-4.8*pow(goal/N,1.02)));
     ratio=.32*ratio+.68*m/(.5+expect);
    }''')
add(' void solve(State&s,double stop){', ''' float rate[505][505]={},slot[505][505]={};
 void counts(){
  for(int t=0;t<n;t++)for(int i=0;i<N;i++){
   int v=p[t][i];if(i)++rate[p[t][i-1]][v];
   ++slot[i][v];
  }
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){
   rate[i][j]=.053*log1p(rate[i][j]*200./n);
   slot[i][j]=.037*log1p(slot[i][j]*180./n);
  }
 }''')
add('    static Band w;double now=BEST_F;', '    if((knobs&4)&&net.n)net.counts();')
add('     if(fit<floor&&n>width/2&&h!=0)continue;', '''     if(knobs&4){
      int a=job[v].last,b=z.from;
      fit+=net.slot[rev?r-1-at:l+at][b]+(rev?net.rate[b][a]:net.rate[a][b]);
     }''')
rep('initprice=0.71,pEnd=0.747;', 'initprice=atof(envs("PRICE","0.71")),pEnd=atof(envs("TAPER",".747"));')
