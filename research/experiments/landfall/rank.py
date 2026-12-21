from build import *
s=replace(base,'static int invK,invQ[505][12],nr[505];','')
s=replace(s,'''static void rerank(const State&s,int u){
 int i=s.pos[u],count=0;''','''static int invK,invQ[505][12],nr[505];
static vector<int> incoming[505];
// Shadow the same placement calculation at both ends of a broken link.
static void rerank(const State&s,int root,bool rev=false){
 int count=0;''')
s=replace(s,''' int*row=PREF.data()+24*u;
 for(int v:preferred[u]){
  int j=s.pos[v],p=s.at(j-1);
  double join=sv(u,v)*s.invQG-0.002*rv(u,v),lost=sv(p,v)*s.invQG-0.002*rv(p,v);''',''' int*row=rev?invQ[root]:PREF.data()+24*root;
 auto&list=rev?incoming[root]:preferred[root];
 for(int alt:list){
  int u=rev?alt:root,v=rev?root:alt,i=s.pos[u],j=s.pos[v];
  int p=s.at(rev?i+1:j-1),a=rev?u:p,b=rev?p:v;
  double join=sv(u,v)*s.invQG-0.002*rv(u,v),lost=sv(a,b)*s.invQG-0.002*rv(a,b);''')
s=replace(s,'  double penV=scale*','  if(rev)swap(dCu,dCv),swap(du,dv);\n  double penV=scale*')
s=replace(s,'  int entry=((penV','  int entry=rev?u:((penV')
s=replace(s,'double forgone=p<0?0:lost-res[p];','double forgone=p<0?0:lost-(rev?bid[p]:res[p]);')
s=replace(s,'(1-gammaX)*bid[v]*alpha','(1-gammaX)*(rev?res[u]:bid[v])*alpha')
s=s.replace('v==preferred[u].front()','alt==list.front()').replace('trust[p]/16.','trust[a]/16.')
s=replace(s,'  nr[v]=n;','  nr[v]=n;incoming[v].assign(invQ[v],invQ[v]+n);')
s=replace(s,'     rerank(s,u);','     rerank(s,u,true);rerank(s,(u+1)%N,true);\n     rerank(s,u);')
save('azimuth',s)
# Refresh only the occupied incoming slots, replacing the current
# predecessor if it is present. No new weights or topological tests.
t=replace(base,'  int n=min(invK,nr[v]);','''  int n=min(invK,nr[v]);
  int tx=n;
  for(int t=0;t<n;t++)if(invQ[v][t]==u){tx=t;break;}''')
t=replace(t,'   else i=s.pos[invQ[v][z-limit]]+1;','''   else i=s.pos[invQ[v][z-limit+(z-limit>=tx&&n<nr[v])]]+1;''')
save('radar',t)
