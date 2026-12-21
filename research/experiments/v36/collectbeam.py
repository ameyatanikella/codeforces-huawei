exec(open('dual.py').read())
# Log each genuinely improving expansion of a prefix, before modifying its parent.
rep('   if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s),won++;','''   if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12){
    if(getenv("DUMP")){
     fprintf(stderr,"WIN %d %d %d %d %.10f",l,r,rev,best,100*(exp(scoreF(p))-exp(s.F()))/U);
     for(int v:s.p)fprintf(stderr," %d",v);for(int v:p)fprintf(stderr," %d",v);fprintf(stderr,"\\n");
    }
    s.init(p);offerBest(s);won++;
   }''')
