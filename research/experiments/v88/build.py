from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace('static LinkHistory recent;', '''static LinkHistory recent;
struct Archive{
 int link[505][12]={},len[505]={},now[505],used=0;
 int src[505],n=0,span=6,policy=0;
 void remember(const State&s){
  n=0;
  for(int k=0;k<N;k++){
   int u=s.p[k],v=s.at(k+1),o=now[u];
   if(used&&o!=v){
    int *a=link[u],j=0;
    while(j<len[u]&&a[j]!=v)++j;
    if(j<len[u])a[j]=a[--len[u]];
    if(o>=0){
     len[u]=min(span,len[u]+1);
     for(int i=len[u]-1;i>0;--i)a[i]=a[i-1];
     a[0]=o;
    }
   }
   now[u]=v;
   if(len[u])src[n++]=u;
  }
  ++used;
 }
 inline int sample(int u,uint64_t bits)const{
  int cnt=len[u];
  if(!cnt)return -1;
  int k=int((bits>>24&255)*cnt>>8);
  if(policy)k=min(k,int((bits>>8&255)*cnt>>8));
  return link[u][k];
 }
} histQ;''')
for v,expr in [('r','((r>>56)*recent.count)>>8'),('a','(a>>56)*recent.count>>8')]:
 a='v=recent.next[u]['+expr+'];if(v<0)return false;'
 assert a in s
 s=s.replace(a,f'''int target=histQ.sample(u,{v});
  if(target>=0)v=target;else if(histQ.policy==2)return false;''')
s=s.replace(' double nextMerge=.625;', ''' histQ.span=atoi(envs("DEPTH","6"));histQ.policy=atoi(envs("POL","0"));
 int step=atoi(envs("STEP","16384"));
 oldP=atoi(envs("OLD","4"));
 double nextMerge=.625;''')
s=s.replace('   if(soft&&dual.mode', '''   if(soft&&!(iters&(step-1)))histQ.remember(s);
   if(soft&&dual.mode''')
s=s.replace(' BADN=0;\n}', ''' if(getenv("TRACE88"))fprintf(stderr,"%ld %ld %d %d\\n",iters,accepted,histQ.used,histQ.n);
 BADN=0;
}''')
Path('research/sources/former_names/solver_v88.cpp').write_text(s)
