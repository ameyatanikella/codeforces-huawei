from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
i=s.index('static void anneal(');j=s.index('// A beam over arbitrary');k=s.index('static void polish(')
s=s[:i]+s[j:k]+s[i:j]+s[k:]
s=s.replace(' int width=244,degree=15,span=112,cap=6;', ''' int width=244,degree=15,span=112,cap=6;
 WindowPenalty *pen=nullptr;
 double debt=0,price=1,charge[M][505];''')
s=s.replace('   z.o=s.PO[b]', '''   if(pen){
    int x=z.early=max(0,z.early-8),y=z.late=min(r-l-z.len,z.late+8);
    for(int t=x;t<=y;t++){
     int delta=(rev?r-t-z.len:l+t)-a;
     int v=0;
     for(int k=a;k<b;k++)v+=pen->multiplier[s.p[k]]*WindowPenalty::distance(s.p[k],k+delta)-pen->D[k];
     charge[i][t]=v*debt/unit;
    }
   }
   z.o=s.PO[b]''')
s=s.replace('double d=t.value+value[v][i]-C*inv;', 'double d=t.value+value[v][i]-C*inv*price-(pen?charge[i][at]:0);')
s=s.replace('   if(!validOrder(p))return;\n   if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s);','''   if(pen){
    ll c=fullCost(p);
    if(c>B)return;
    int total=0;
    for(int i=0;i<N;i++)total+=pen->multiplier[p[i]]*WindowPenalty::distance(p[i],i);
    if(scoreF(p)-s.F()>(price-1)*(c-s.cost)*INV_B+debt*(total-pen->total)+1.e-12){
     s.init(p);pen->init(s);pen->total=total;
     for(int i=0;i<N;i++)pen->prefix[i+1]=pen->prefix[i]+pen->D[i];
     if(!total)offerBest(s);
    }
   }else if(validOrder(p)&&fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s);''')
s=s.replace(' double nextMerge=.625;', ''' double nextMerge=.625;
 static Band coarse;
 double onset=atof(envs("BEGIN",".39")),share=atof(envs("SHARE",".14")),next=onset;
 coarse.width=atoi(envs("BEAM","40"));coarse.chance=1;
 coarse.span=atoi(envs("SPAN","100"));
 double period=atof(envs("PERIOD",".025"));
 RNG cr(815003);''')
s=s.replace('   if(soft&&dual.mode', '''   if(soft&&N>=100&&frac>=next&&frac<.971){
    next=frac+period;
    coarse.pen=&win;coarse.price=price;coarse.debt=pressure;
    coarse.apply(s,cr,min(deadline,t+period*share/invDur));
   }
   if(soft&&dual.mode''')
s=s.replace('    w.apply(cur,rng,TL*.98);','    w.width=atoi(envs("FINAL","96"));w.apply(cur,rng,TL*.98);')
Path('research/sources/former_names/solver_v62.cpp').write_text(s)
