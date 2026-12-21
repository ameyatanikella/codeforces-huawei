exec(open('core.py').read())
pre('static int nextK,stepK;', '''static int distant,lengths,limitF;''')
pre(' const double lose=2.4;', ''' distant=atoi(envs("NEW","4"));lengths=atoi(envs("LEN","2"));limitF=atoi(envs("FROM","20"));''')
rep('  int trials=span?nextK:0;', '''  int trials=(span?limitF:0)+2*distant*lengths;''')
rep('   {\n    int z=(t>>1)%span;', '''   if(!span||t>=limitF){
    int sel=span?t-limitF:t;
    int j=sel/(2*distant)+1;
    int a=g,b=g,k,r=(sel>>1)%distant;
    if(sel&1){
     b+=j;if(b>=N)continue;
     int x=s.p[b-1];if(r>=PREFN[x])continue;
     k=s.pos[PREF[x*24+r]&65535];
    }else{
     a-=j;if(a<=0)continue;
     int x=s.p[a];if(r>=nr[x])continue;
     k=1+s.pos[invQ[x][r]];
    }
    if(a<=k&&k<=b)continue;
    h.a=min(a,k);h.c=max(k,b)-1;h.b=k<a?a:b;
   }else{
    int z=(t>>1)%span;''')
rep(' nextK=30;stepK=5;', ' nextK=30;stepK=atoi(envs("SK","5"));')
rep('static int nextK,stepK;','static int stepK;')
rep(' nextK=30;','')
put("lab.cpp")
