from pathlib import Path
exec(Path('build13.py').read_text().split("Path('lab.cpp')")[0])
s=s.replace('int uph','int uph')
insert('static void makeCandidates(','''static vector<vector<int>> incoming;
static int share,period,clockR;
static int orientation[505];''')
insert(' PREF.assign((size_t)N*24,0);',''' incoming.resize(N);
 for(int a=0;a<N;++a){
  auto&row=incoming[a];
  for(int b=0;b<N;++b)if(weight[b][a]>-1e6)row.push_back(b);
  int m=min((int)row.size(),24);
  partial_sort(row.begin(),row.begin()+m,row.end(),[&](int x,int y){
   return weight[x][a]-alpha*res[x]>weight[y][a]-alpha*res[y];
  });
  row.resize(m);
 }''')
i=s.index('static void rerank(');j=s.index('  int j=s.pos[v],p=s.at(j-1);',i)
s=s[:i]+'''static void rerank(const State&s,int t){
 int count=0;
 bool rev=(clockR%period)<share;
 orientation[t]=rev;
 int*row=PREF.data()+24*t;
 double key[24],scale=.002+100*s.invQG;
 const auto&list=rev?incoming[t]:preferred[t];
 PREFN[t]=int(list.size());
 for(int member:list){
  int u=rev?member:t,v=rev?t:member,i=s.pos[u];
'''+s[j:]
rep('  int entry=((penV<=penU?2:1)<<16)|v;', '''  if(rev){p=y;lost=q(u,y);}
  int entry=((penV<=penU?2:1)<<16)|member;''')
rep('lost-res[p])-(1-gammaX)*alpha*bid[v]','lost-(rev?bid[p]:res[p]))-(1-gammaX)*alpha*(rev?res[u]:bid[v])')
rep('if(v==preferred[u].front())','if(member==list.front())')
rep('   prefDir=entry>>16;', '   prefDir=entry>>16;\n   if(orientation[px])swap(x,y);')
rep('coalBwd[px]', 'coalBwd[s.p[x]]')
rep(' int y=s.pos[v];\n if(y==x||y==x+1)return false;', ''' if((e>>16)&&orientation[u])swap(u,v),x=s.pos[u];
 int y=s.pos[v];
 if(y==x||y==x+1)return false;''')
rep(' const int speed=', ''' share=atoi(envs("SH","2"));period=atoi(envs("PER","4"));
 const int cadence=atoi(envs("CAD","65536")),flip=atoi(envs("FLIP","0"));
 const int speed=''')
rep('     rerank(s,u);','''     clockR=iters/cadence+(flip?u/2:0);
     rerank(s,u);''')
s=s.replace('envs("SHOVE",".026")','envs("SHOVE",".01")').replace('envs("LOCK",".2")','envs("LOCK",".08")').replace('envs("REC",".1")','envs("REC",".03")')
Path('lab.cpp').write_text(s)
