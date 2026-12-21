from build import *
def ribbon(z,mode=None):
 z=replace(z,' int size=3840;', ''' int size=3840;
 int mode=0;
 struct Cursor{
  int idx;
  int16_t lower[505],upper[505];
  void init(int id,const int16_t*path){
   idx=id;
   int pos[505];for(int i=0;i<N;i++)pos[path[i]]=i;
   for(int u=0;u<N;u++){
    int l=0,r=N-1;
    for(int v:pred[u])l=max(l,1+pos[v]);
    for(int v:succ[u])r=min(r,pos[v]-1);
    lower[u]=l;upper[u]=r;
   }
  }
 } curs[48];''')
 z=replace(z,'  int by[M];\n  for(int k=0;k<N;k++){','''  int by[M];
  int radius=mode&1?3:mode&2?12:6;
  int samples=min(r,mode&4?1:mode&8?32:8);
  if((mode&16)&&!offset&&n<3000)samples=0;
  for(int t=0;t<samples;t++){
   int j=t==0?r-1:mode&32?r-1-t:r-1-t*min(r-1,650)/(samples-1);
   curs[t].init(j,p[j+offset]);
  }
  for(int k=0;k<N;k++){''')
 z=replace(z,'   int q=0;\n   int ref=s.p[k]', '''   // Expand the recorded topological prefixes by a single delayed or
   // promoted task. Complete each new set only through ordinary one-job
   // transitions. The prefix then pays its exact bill and position checks.
   if(k+1<N){
    for(int h=0;h<samples&&y->count<M;h++){
     auto&cur=curs[h];int j=cur.idx;
     auto a=p[j+offset];
     int rad=h||!(mode&64)?radius:radius*3;
     int last=min(N,k+1+rad);
     for(int i=k;i>=max(0,k-rad+1)&&y->count<M;i--){
      int d=a[i];
      if(cur.upper[d]<=k||hi[d]<=k)continue;
      int top=(i==k||mode&128)?last:k+2;
      for(int b=k+1;b<top&&y->count<M;b++){
       int f=a[b];
       if(cur.lower[f]>k||lo[f]>k||isAnc(f,d))continue;
       y->add(bits[j]^key[d]^key[f],trace[j]^tag[d]^tag[f]);
      }
     }
    }
   }
   int q=0;
   int ref=s.p[k]''')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n net.mode='+(str(mode) if mode is not None else 'atoi(envs("TRIAL","0"))')+';')
 return z.replace('fade=.058','fade=.075').replace('limitR=.50','limitR=.34')
if __name__=='__main__':
 from crossing import audit
 from cpu import cpu
 z=ribbon(kagu())
 a=audit(replace(z,'struct Filter{','static int debt=0;\nstruct Filter{'))
 if len(sys.argv)>1:many({'cpu_ribbon':cpu(z),'ribbonAud':a})
 else:print(len(z),len(a))
