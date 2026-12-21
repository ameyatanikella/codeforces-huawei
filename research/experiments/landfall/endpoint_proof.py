from build import *
# Hold the walk fixed, solve the final Trellis exactly twice with identical
# prefix archive and incumbent. Isolate endpoint contribution from wall noise.
s=replace(base,'''   cur=BEST.p.empty()?cur:BEST;

   if(N>=50&&!BEST.p.empty()){''','''   if(!BEST.p.empty()){
    State ref=BEST;
    int count=net.n;
    double f=BEST_F;
    bool eligible=net.n&&cur.p!=BEST.p&&cur.cost<=B&&validOrder(cur.p);
    bool same=net.n&&equal(cur.p.begin(),cur.p.end(),net.p[net.n-1]);
    State x=ref;
    if(net.n)net.solve(x,1e8);
    double a=BEST_F;
    BEST=ref;BEST_F=f;
'''+endpt+'''
    x=ref;
    if(net.n)net.solve(x,1e8);
    double b=BEST_F;
    fprintf(stderr,"%d %d %d %.13g %.13g %.13g %.9f\\n",count,eligible,same,a-f,b-f,b-a,1.-double(ref.cost)/B);
    if(net.n>net.size||!validOrder(BEST.p)||fullCost(BEST.p)>B)abort();
   }
   cur=BEST.p.empty()?cur:BEST;
   if(false){''')
s=replace(s,'  polish(s,TL*0.994);','  if(false)polish(s,TL*0.994);')
s=replace(s,'  if(!BEST.p.empty()&&elapsed()<TL){','  if(false){')
save('shoreproof',s)
