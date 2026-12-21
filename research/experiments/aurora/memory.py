# Path-local alternative lists, in both directions. Only rotations
# which change adjacency add a candidate to the undo history.
inject('static bool chainStep(','''
struct Alternatives{
 int to[505][4],from[505][4];
 void clear(){memset(this,-1,sizeof(*this));}
 static inline void see(int*p,int v){
  if(p[0]==v)return;
  if(p[1]!=v){if(p[2]!=v)p[3]=p[2];p[2]=p[1];}
  p[1]=p[0];p[0]=v;
 }
 void observe(const State&s){
  for(int i=1;i<N;i++){
   int a=s.p[i-1],b=s.p[i];see(to[a],b);see(from[b],a);
  }
 }
 void flip(){for(int i=0;i<N;i++)swap(to[i],from[i]);}
} undoList;
static int takeHist,skipHist,trailWidth;
static double historyStart;
''')
change('  int trials=span?nextK:0;', '''  int trials=span?nextK:0;
  int A=takeHist,B0=takeHist;
  if(A&&undoList.to[u][0]==v)A++;
  if(B0&&undoList.from[v][0]==u)B0++;
  if(takeHist&&depth>=skipHist){
   int a=0,b=0;
   for(int k=0;k<trailWidth;k++){
    int x=undoList.to[u][min(3,k+A-1)],y=undoList.from[v][min(3,k+B0-1)];
    if(x>=0&&x!=v)++a;
    if(y>=0&&y!=u)++b;
   }
   trials+=2*(a+b);
  }''')
change('''   if(z<limit)j=s.pos[PREF[u*24+z]&65535];
   else i=s.pos[invQ[v][z-limit]]+1;''','''   if(takeHist&&depth>=skipHist&&z<limit&&z<trailWidth&&undoList.to[u][min(3,z+A-1)]>=0)
    j=s.pos[undoList.to[u][min(3,z+A-1)]];
   else if(takeHist&&depth>=skipHist&&z>=limit&&z-limit<trailWidth&&undoList.from[v][min(3,z-limit+B0-1)]>=0)
    i=s.pos[undoList.from[v][min(3,z-limit+B0-1)]]+1;
   else if(z<limit)j=s.pos[PREF[u*24+max(0,z-(takeHist&&depth>=skipHist?trailWidth:0))]&65535];
   else i=s.pos[invQ[v][max(0,z-limit-(takeHist&&depth>=skipHist?trailWidth:0))]]+1;''')
change('double reflect=.45;', '''double reflect=.45;
 undoList.clear();
 int sampling=atoi(envs("SAMPLE","1024"));
 historyStart=atof(envs("MSTART",".45"));skipHist=atoi(envs("MIN","1"));
 trailWidth=atoi(envs("WIDTH","1"));''')
change('    mirror(s,win,shortlist);','    mirror(s,win,shortlist);undoList.flip();')
inject('   if(soft&&dual.mode','''   takeHist=frac>=historyStart;
   if(soft&&!(iters&(sampling-1)))undoList.observe(s);''')
