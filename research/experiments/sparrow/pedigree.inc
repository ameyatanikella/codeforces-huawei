// First discovery and most recent reinstatement of each active join.
// Report the source of joins in the final answer separately from their
// frequency. Reverse sweeps use the same identities as forward sweeps.
struct Pedigree{
 struct Event{
  int trial=0,offered=0,entered=0,move=0,changed=0,fresh=0,first=0,last=0;
 };
 Event row[6][40];
 int next[505],phase=0,type=0,depth=0,source=0,rev=0,begin=0;
 short born[505][505],recent0[505][505];
 void start(const State&s){
  fill_n(next,N,N);begin=1;note(s,0);
 }
 void note(const State&s,int id){
  Event&r=row[phase][id];r.move++;
  for(int j=0;j+1<N;j++){
   int x=s.p[j],y=s.p[j+1];if(mirrored)swap(x,y);
   if(next[x]!=y){
    next[x]=y;
    ++r.changed;
    short tag=phase*40+id+1;
    recent0[x][y]=tag;
    if(!born[x][y])born[x][y]=tag,++r.fresh;
   }
  }
  next[s.p[mirrored?0:N-1]]=N;
 }
 void trial(int id){type=id;row[phase][id].trial++;}
 void regular(const State&s){note(s,type);}
 void repair(const State&s){
  int k=depth==0?0:depth==1?1:depth<=3?2:3;
  note(s,9+(type-1)*4+k);
 }
 void show(const State&s){
  if(!begin||s.p.empty())return;
  for(int j=0;j+1<N;j++){
   int x=s.p[j],y=s.p[j+1];if(mirrored)swap(x,y);
   if(!born[x][y])born[x][y]=recent0[x][y]=5*40+40;
   int a=born[x][y]-1,b=recent0[x][y]-1;
   row[a/40][a%40].first++;row[b/40][b%40].last++;
  }
  for(int i=0;i<6;i++)for(int j=0;j<40;j++){
   auto e=row[i][j];
   if(e.move||e.trial||e.first||e.last)fprintf(stderr,"life %d %d %d %d %d %d %d %d %d %d\n",i,j,e.trial,e.offered,e.entered,e.move,e.changed,e.fresh,e.first,e.last);
  }
 }
} pedigree;
