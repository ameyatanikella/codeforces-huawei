"""Generalize the two-list move to handles appearing in either order."""

exec(open("splitbeam.py").read())
rep(
    "// Fix a backward request, choose the number of jobs that will precede v,",
    "// Fix a request in either orientation and the number of jobs before v,",
)
rep(
    ' int width=atoi(envs("PER","2")),stride=',
    ' int direction=atoi(envs("DIR","1"));\n int width=atoi(envs("PER","2")),stride=',
)
rep(
    " struct Choice{U64 mask=0;double gain=0,key=0;Move m;int diff=0;};",
    """ struct Choice{U64 mask=0;double gain=0,key=0;Move m;int diff=0;bool forward=false;};
 static int item(const State&s,int a,int e,int k,bool forward){
  return s.p[forward&&(!k||k==e-a-1)?e-1-k:a+k];
 }
 long long winners[2]={},miss[2]={};""",
)
rep(
    "double scatter,unsigned mark,Choice&ans){",
    "double scatter,unsigned mark,Choice&ans,bool forward=false){",
)
rep(
    "  int u=s.p[e-1],v=s.p[a];\n  if(WindowPenalty::distance(u,a+H-1)>8",
    """  int u=s.p[e-1],v=s.p[a];if(forward)swap(u,v);
  if(WindowPenalty::distance(u,a+H-1)>8""",
)
rep(
    "  cur[0].q[0]={0,0,l,u,0,0,0,0,0,0};",
    """  // The virtual input is v I u in both directions. Price the swap
  // relative to the actual u I v once when the request is forward.
  ll extra=forward?O[v]*PIN[u]-O[u]*PIN[v]+(O[v]-O[u])*(s.PP[e-1]-s.PP[a+1])
              +(PIN[u]-PIN[v])*(s.PO[e-1]-s.PO[a+1]):0;
  cur[0].q[0]={0,extra,l,u,0,0,0,0,0,0};""",
)
rep("   int x=s.p[a+k];original(x);", "   int x=item(s,a,e,k,forward);original(s.p[a+k]);")
rep(
    "    int f=s.pos[j]-a;if(f>=0)must|=U64(1)<<f;",
    """    int f=s.pos[j]-a;if(f>=int(forward))must|=U64(1)<<f;""",
)
rep(
    "   bool left=k==m-1||isAnc(u,x),right=k==0||isAnc(x,v);",
    """   // In the real order, every interior ancestor of the last job
   // must go left, and every descendant of the first must go right.
   bool left=k==m-1||isAnc(s.p[e-1],x),right=k==0||isAnc(x,s.p[a]);""",
)
rep("ans={t.right,value,z,b,diff};", "ans={t.right,value,z,b,diff,forward};")
rep("z[(p.mask>>k&1)?h++:l++]=s.p[a+k];", "z[(p.mask>>k&1)?h++:l++]=item(s,a,b,k,p.forward);")
rep(
    "   int a=s.pos[v],e=s.pos[u]+1,m=e-a;",
    """   int a=s.pos[v],e=s.pos[u];
   bool forward=e<a;
   if((direction==1&&!forward)||(direction==2&&forward))continue;
   if(forward)swap(a,e);
   int m=++e-a;""",
)
rep(
    "   for(int k=a;k<e;++k)h+=recent.rank[s.p[k]][slot]<=z;",
    """   h=1;for(int k=a+1;k<e-1;++k)h+=recent.rank[s.p[k]][slot]<z;""",
)
rep("pressure,heat/invT,seed>>14,best);", "pressure,heat/invT,seed>>14,best,forward);")
rep(
    "   if(!ok)return false;\n   int blocks=",
    "   if(!ok){++miss[forward];return false;}\n   ++winners[forward];int blocks=",
)
add(
    ' if(mainPass&&shortlist)fprintf(stderr,"DIVIDE ',
    r""" if(mainPass&&shortlist)fprintf(stderr,"FORWARD %lld %lld %lld %lld\n",branch.winners[0],branch.winners[1],branch.miss[0],branch.miss[1]);""",
)
