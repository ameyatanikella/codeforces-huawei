exec(open('core.py').read())
rep('static int invK,invQ[505][12],nr[505];','')
pre('static inline bool quick(','''static int invK,invQ[505][12],nr[505],reverseK,flipK;
static inline void reversePick(const State&s,int&u,int&v,int&e,uint64_t t){
 int pick=s.at(s.pos[u]+1);
 if(pick>=0&&nr[pick]){
  v=pick;
  u=invQ[pick][slotsQ[min(nr[pick],flipK)][t>>35&31]];
  e=0;
 }
}''')
rep(' int y=s.pos[v];\n if(y==x||y==x+1)return false;\n bool left=x<y;', ''' if(int(r>>32&7)<reverseK){reversePick(s,u,v,e,r);x=s.pos[u];}
 int y=s.pos[v];
 if(y==x||y==x+1)return false;
 bool left=x<y;''')
rep(' int j=s.pos[v];if(i==j||i-1==j)return false;', ''' if(int(a>>32&7)<reverseK){reversePick(s,u,v,e,a);i=s.pos[u]+1;}
 int j=s.pos[v];if(i==j||i-1==j)return false;''')
pre(' const double lose=2.4;', ''' reverseK=atoi(envs("REV","3"));flipK=atoi(envs("RANK","7"));''')
put("lab.cpp")
