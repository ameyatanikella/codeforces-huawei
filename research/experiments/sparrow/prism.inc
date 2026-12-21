// Each topological order offers its first not-yet-taken job. The used set is
// the union of three prefixes and identifies a canonical triple of cursors.
// Exact for the linearized objective on this family when the cap is not hit.
// Each layer pays all earlier token charges for one more job. Reverse sweeps
// use suffixes instead, with inputs and outputs interchanged.
struct Prism {
 static constexpr int H=1<<18,M=146000;
 static constexpr double bad=-1.e28;
 struct Node{double val[3];unsigned arc[3],key;};
 Node table[M+2];
 int index[H],when[H];
 int row[3][505],rank[3][505];
 int stamp=0,used=0,cap=M,hit=0,calls=0;
 ll states=0;
 bool reverse=false;
 double fee,slope,soft;
 double edge(int u,int v)const{
  unsigned e=reverse?junction[v][u]:junction[u][v];
  return slope*(e&524287)-.000002*(e>>19);
 }
 int visit(int a,int b,int c,int time,ll tokens){
  unsigned k=(a<<18)|(b<<9)|c;
  int x=(k*0x9e3779b9u)>>14;
  while(when[x]==stamp){
   int id=index[x];
   if(table[id].key==k)return id;
   x=(x+1)&(H-1);
  }
  if(used>=cap)return 0;
  int id=index[x]=++used;
  when[x]=stamp;Node &r=table[id];r.key=k;
  int pos=reverse?N-1-time:time;
  int f[3]={row[0][a],row[1][b],row[2][c]};
  for(int d=0;d<3;d++){
   int u=f[d];r.val[d]=bad;r.arc[d]=0;
   if((d&&u==f[0])||(d==2&&u==f[1]))continue;
   int debt=max({0,lo[u]-pos,pos-hi[u]});
   if(debt>(soft?8:0))continue;
   double score=-fee*tokens*(reverse?O[u]:PIN[u])-soft*debt;
   if(time+1==N){r.val[d]=score;r.arc[d]=u;continue;}
   int i=a,j=b,l=c;
   if(f[0]==u)do{++i;}while(i<N&&(rank[1][row[0][i]]<b||rank[2][row[0][i]]<c));
   if(f[1]==u)do{++j;}while(j<N&&(rank[0][row[1][j]]<a||rank[2][row[1][j]]<c));
   if(f[2]==u)do{++l;}while(l<N&&(rank[0][row[2][l]]<a||rank[1][row[2][l]]<b));
   int next=visit(i,j,l,time+1,tokens+(reverse?PIN[u]:O[u]));
   if(!next)continue;
   Node &q=table[next];int side=0;double value=bad;
   for(int z=0;z<3;z++)if(q.val[z]>bad*.5){
    double v=q.val[z]+edge(u,q.arc[z]&511);
    if(v>value)value=v,side=z;
   }
   if(value>bad*.5)r.arc[d]=u|(next<<9)|(side<<27),r.val[d]=score+value;
  }
  return id;
 }
 double solve(const vector<int>&x,const vector<int>&y,const vector<int>&z,double inv,double price,bool rev,vector<int>&ans,double penalty=0,int budget=M){
  reverse=rev;fee=INV_B*price;slope=inv*.001;soft=penalty;
  used=0;cap=min(budget,M);++stamp;++calls;
  for(int i=0;i<N;i++){
   int j=reverse?N-i-1:i;
   rank[0][row[0][i]=x[j]]=i;rank[1][row[1][i]=y[j]]=i;rank[2][row[2][i]=z[j]]=i;
  }
  int first=visit(0,0,0,0,0);
  hit+=used>=cap;states+=used;
  Node *h=table+first;
  int d=max_element(h->val,h->val+3)-h->val;
  double v=h->val[d];
  if(v<=bad*.5){ans.clear();return bad;}
  ans.resize(N);
  for(int i=0;i<N;i++){
   unsigned w=h->arc[d];ans[reverse?N-1-i:i]=w&511;
   d=w>>27;h=table+((w>>9)&262143);
  }
  return v;
 }
} prism;
