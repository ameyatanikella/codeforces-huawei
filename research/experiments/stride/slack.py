inject('static inline bool precedenceBlock(','''
// Count just the edges crossing a cut. For a rotation, every such
// constraint changes sign, and all other signs are invariant.
static int debt;
static inline int crossing(const State&s,const Move&m){
 int a=m.a,b=m.b,c=m.c;
 bool right=b-a<=c-b+1;
 int x=right?a:b,y=right?b:c+1,l=right?b:a,r=right?c+1:b,z=0;
 for(int k=x;k<y;k++){
  for(int v:succ[s.p[k]])z+=s.pos[v]>=l&&s.pos[v]<r;
  for(int v:pred[s.p[k]])z-=s.pos[v]>=l&&s.pos[v]<r;
 }
 return right?z:-z;
}''')
change('if(soft&&dual.mode','if(soft&&!debt&&dual.mode')
change('if(mainPass&&shortlist)net.save','if(mainPass&&shortlist&&!debt)net.save')
change('if(soft){\n      // The incumbent', 'if(soft){\n      debt=0;\n      // The incumbent')
change('double nextMerge=.625;','''double nextMerge=.625;
 double baseDebt=atof(envs("EDGE",".54")),closeAt=atof(envs("CLOSE",".66")),bond=0.;
 int maxDebt=atoi(envs("DEBT","25"));
 bool relax=soft&&arcs;
 auto restore=[&](){
  relax=false;
  if(!debt)return;
  debt=0;auto p=repairToward(s.p);
  if(validOrder(p)&&fullCost(p)<=B)s.init(p);
  else s=BEST;
  win.total=0;win.init(s);offerBest(s);
 };''')
inject('   if(soft&&!debt&&dual.mode','''   if(relax&&frac>=closeAt)restore();
   bond=scale*(baseDebt+4.*pow(min(1.,frac/closeAt),7));''')
change('if(iters&&!win.total)++feasibleSamples;', 'if(iters&&!win.total&&!debt)++feasibleSamples;')
change('if(d+grant>bump&&precedenceBlock(s,m)){','if(d+grant>bump&&precedenceBlock(s,m)){')
change('++accepted;if(!win.total)offerBest(s);\n     }','++accepted;if(!win.total&&!debt)offerBest(s);\n     }')
change('static double origin,extension,recovery;', 'static double origin,extension,recovery;')
change('oldKey[depth]={s.cost,s.Gi,s.Ei};','int beforeDebt=debt;if(debt)debt+=crossing(s,m);\n oldKey[depth]={s.cost,s.Gi,s.Ei};')
change('if(v==w.forbidden)return false;\n turn(s,w,m,v);', 'if(v==w.forbidden){debt=beforeDebt;return false;}\n turn(s,w,m,v);')
change('turn(s,w,h,p);return true;', 'if(debt)debt+=crossing(s,h);\n    turn(s,w,h,p);return true;')
change('turn(s,w,inv,-v);return false;', 'turn(s,w,inv,-v);debt=beforeDebt;return false;')
change('if(d+coin+pressure*old<=0){rescue(0);continue;}', '''if(debt&&m.type)continue;
   int dc=0;
   if(!m.type&&relax&&d+coin+pressure*old+min(debt,3)*bond>0){
    dc=crossing(s,m);d-=dc*bond;
    if(debt+dc>maxDebt)continue;
   }
   if(d+coin+pressure*old<=0){if(!dc)rescue(0);continue;}''')
change('if(!(m.type==2?fourPrec(s,m):m.type?precedenceSwap(s,m):precedenceBlock(s,m))){','''if(!(m.type==2?fourPrec(s,m):m.type?precedenceSwap(s,m):relax||precedenceBlock(s,m))){''')
change('if(!m.type)turn(s,win,m,diff);else{','if(!m.type){debt+=dc;turn(s,win,m,diff);}else{')
change('if(!win.total&&(d>0||soft||price!=1.0)','if(!debt&&!win.total&&(d>0||soft||price!=1.0)')
change(' closeWindows();\n offerBest(s);',' restore();closeWindows();\n offerBest(s);')
