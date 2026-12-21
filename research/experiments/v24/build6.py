exec(open('build5.py').read().rsplit("put('lab.cpp')",1)[0])
exec(open('trim.py').read())
pre('static int repeatK', '''// A relocation always has one broken outgoing seam and one incoming
// seam. Compare short possible cuts by how much value can be recovered
// when the old neighbors are rejoined, before choosing the destination.
static int detL[505][4],detR[505][4],detK,detN;
static double detachP;
static void detachment(const State&s,int u){
 int p=s.pos[u];double t=(.001+38*s.invQG)*detachP;
 auto val=[&](int a,int b){return sv(a,b)*s.invQG-.002*rv(a,b);};
 for(int d=0;d<=1;d++){
  int *row=d?detR[u]:detL[u],n=min(detN,d?N-p:p+1);
  double cand[4]={-1e8,-1e8,-1e8,-1e8};
  int a=s.at(p-1),b=s.at(p+1);
  for(int l=1;l<=n;l++){
   int i=d?p+l:p+1-l,x=s.at(i-1),y=s.at(i);
   double q=(d?val(a,y):val(x,b))-val(x,y)-t*l;
   if(q<=cand[3])continue;
   int k=3;
   while(k&&q>cand[k-1]){cand[k]=cand[k-1];row[k]=row[k-1];--k;}
   cand[k]=q;row[k]=l;
  }
  for(int k=n;k<4;k++)row[k]=1;
 }
}''')
cut('static int detL[505]', 'static int repeatK', s[s.index('static int detL[505]'):s.index('static int repeatK')])
part=s[s.index('// A relocation always'):s.index('static int repeatK')]
s=s.replace(part,'')
pre('static inline bool quick(',part)
rep(' int z=side?y+gap:x+1-gap;', ''' if(int(r>>44&15)<detK){
  int k=int((r>>60&3)&(r>>54&3));
  gap=side?detR[v][k]:detL[u][k];
 }
 int z=side?y+gap:x+1-gap;''')
pre(' const int liftR=', ''' detK=atoi(envs("DET","5"));detN=atoi(envs("DL","10"));detachP=atof(envs("DP",".035"));
 if(detK&&N>=50)for(int u=0;u<N;u++)detachment(s,u);''')
pre('     rerank(s,u);','     if(detK)detachment(s,u),detachment(s,(u+1)%N);')
s=s.replace('REC","1','REC","0')
put('lab.cpp')
