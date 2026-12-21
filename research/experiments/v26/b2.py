exec(open('base.py').read())
pre('static int nextK,stepK;', '''static int reach,tri,route,hit,spun,ace;''')
pre(' nextK=48;stepK=4;', ''' reach=atoi(envs("REACH","18"));tri=atoi(envs("TRI","2"));route=atoi(envs("SIDE","3"));''')
rep(' nextK=48;stepK=4;', ' nextK=atoi(envs("NK","48"));stepK=atoi(envs("SK","4"));')
cut('  for(int t=0;t<nextK&&span;++t){','   if(k==a||k==b)continue;', '''  int extra=2*tri*span;
  for(int t=-extra;t<nextK&&span;++t){
   int z=t<0?((-1-t)>>1)%span:(t>>1)%span;
   int i=g,j=g;
   if(z<limit)j=s.pos[PREF[u*24+z]&65535];
   else i=s.pos[invQ[v][z-limit]]+1;
   if(j==i||j==i-1)continue;
   int a=min(i,j),b=max(i,j),k;
   if(t<0){
    int r=(-1-t)/(2*span);
    if(t&1){
     if(!(route&1)||!j)continue;
     int y=s.p[j-1];if(PREFN[y]<=r)continue;
     k=s.pos[PREF[y*24+r]&65535];
    }else{
     if(!(route&2)||i>=N)continue;
     int x=s.p[i];if(nr[x]<=r)continue;
     k=s.pos[invQ[x][r]]+1;
    }
    if(i<j?(k>=i&&k<=j):(k<=j||k>=i))continue;
    if(min({abs(k-i),abs(k-j),b-a})>reach)continue;
    ++spun;
   }else{
    bool side=t&1;int len=1+t/(2*span);
    if(i>j)k=side?min(b-1,a+len):max(a+1,b-len);
    else k=side?min(N,b+len):max(0,a-len);
   }
''')
rep('if(gain>0){applyMove(s,h);','if(gain>0){++hit;ace+=t<0;applyMove(s,h);')
pre(' BADN=0;\n}', ''' if(getenv("LOG"))fprintf(stderr,"%d/%d/%d/%ld/%ld",ace,spun,hit,accepted,iters);''')
put("lab.cpp")
