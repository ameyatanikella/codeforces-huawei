from pathlib import Path
exec(Path('build12.py').read_text().split("\nPath('lab.cpp')")[0])
insert('static void makeCandidates(', '''static vector<vector<int>> incoming;
static int backward[505][24],reverseRate;''')
insert(' PREF.assign((size_t)N*24,0);',''' incoming.assign(N,{});
 for(int a=0;a<N;a++){
  auto&row=incoming[a];
  for(int b=0;b<N;b++)if(weight[b][a]>-1e6)row.push_back(b);
  int m=min((int)row.size(),24);
  partial_sort(row.begin(),row.begin()+m,row.end(),[&](int x,int y){
   return weight[x][a]-alpha*res[x]>weight[y][a]-alpha*res[y];
  });
  row.resize(m);fill_n(backward[a],24,a);
 }''')
rep('static void rerank(const State&s,int u){\n int i=s.pos[u],count=0;', '''static void rerank(const State&s,int target,bool rev=false){
 int count=0;''')
rep(' int*row=PREF.data()+24*u;\n for(int v:preferred[u]){',''' int*row=rev?backward[target]:PREF.data()+24*target;
 const auto& src=rev?incoming[target]:preferred[target];
 for(int w:src){
  int u=rev?w:target,v=rev?target:w,i=s.pos[u];''')
rep('2:1)<<16)|v;','2:1)<<16)|w;')
rep('  double forgone=p<0?0:lost-res[p];','''  if(rev){p=s.at(i+1);lost=sv(u,p)*s.invQG-.002*rv(u,p);}
  double forgone=p<0?0:lost-(rev?bid[p]:res[p]);''')
rep('-(1-gammaX)*bid[v]*alpha','-(1-gammaX)*(rev?res[u]:bid[v])*alpha')
rep('if(v==preferred[u].front())value+=.35*scale;', 'if(w==src.front())value+=.35*scale;')
rep('trust[p]/16.0','trust[rev?u:p]/16.0')
insert('static inline bool quick(','''static inline void mirror(int&u,int&v,int&e,uint64_t r){
 int w=min(10,(int)incoming[u].size());
 if(!w)return;
 int n=1+int((r>>36&255)*w>>8);
 e=backward[u][(r>>23&255)*n>>8];
 v=u;u=e&65535;
}''')
rep(' int y=s.pos[v];\n if(y==x||y==x+1)return false;', ''' if(int(r>>52&15)<reverseRate&&(e>>16))mirror(u,v,e,r),x=s.pos[u];
 int y=s.pos[v];
 if(y==x||y==x+1)return false;''')
rep(' int j=s.pos[v];if(i==j||i-1==j)return false;', ''' if(int(b>>60)<reverseRate&&(e>>16))mirror(u,v,e,b),i=s.pos[u]+1;
 int j=s.pos[v];if(i==j||i-1==j)return false;''')
rep('rerank(s,(u+1)%N);','''rerank(s,(u+1)%N);
     if(reverseRate){rerank(s,u,true);rerank(s,(u+1)%N,true);}''')
insert(' const bool adapt=', ' reverseRate=atoi(envs("BACK","6"));')
s=s.replace('envs("CHANCE","4")','envs("CHANCE","7")').replace('envs("KEEP","1.4")','envs("KEEP","1.25")')
Path('lab.cpp').write_text(s)
