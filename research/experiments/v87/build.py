from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace('static int oldP=2','''static int region,beginAt;
static double tempR=0;
static int oldP=2''')
for a in ['a','r']:
 s=s.replace(f' if(int({a}>>56&15)<activeP&&na)u=active',f' if(region)u=s.p[beginAt+int(((uint64_t)(uint32_t){a}*region)>>32)];\n else if(int({a}>>56&15)<activeP&&na)u=active')
s=s.replace('if(heat>.5&&N>=50)edgePrices','if(!region&&heat>.5&&N>=50)edgePrices')
s=s.replace(' scan=2;term=.6;', ' if(!region){scan=2;term=.6;').replace(' edgeScale*=INV_B;',' edgeScale*=INV_B;}')
s=s.replace(' if(N>=50)for(double &d:shock)', ' if(!region&&N>=50)for(double &d:shock)')
s=s.replace('if(invK&&N>=50)prepareIncoming();', 'if(!region&&invK&&N>=50)prepareIncoming();')
s=s.replace(' if(shortlist)initQ(shortlist);',' if(!region&&shortlist)initQ(shortlist);')
s=s.replace(' double Tend=adapt?', ' if(region)T0=scale*tempR;\n double Tend=region?scale*.018:adapt?')
s=s.replace(' double nextMerge=.625;', ' double nextMerge=region?2.:.625;')
s=s.replace('if(mainPass&&shortlist)net.save', 'if(!region&&mainPass&&shortlist)net.save')
s=s.replace('   if(soft&&dual.mode','   if(region)fraction=.5+.5*frac;\n   if(soft&&dual.mode')
s=s.replace('    if(mainPass)price=', '    if(!region&&mainPass)price=')
s=s.replace('    double u=frac/stopsoft;', '    double u=(region?.55+.45*frac:frac)/stopsoft;')
s=s.replace('if(adapt&&iters&&', 'if(!region&&adapt&&iters&&')
s=s.replace('   tick=1+timeoutR+int(iters>>10);','   static int dt=0; tick=1+timeoutR+int(iters>>10)+(region?dt:0); if(region&&!(iters&1023))++dt;')
s=s.replace('int main(','''static int rounds,wins;
static void localize(State&s,RNG&r,double stop){
 int size=atoi(envs("SIZE","96"));
 double slice=atof(envs("SLICE",".025")),start=atof(envs("TR",".12"));
 while(elapsed()+.002<stop){
  s=BEST;double old=BEST_F;
  region=min(N,max(20,size/2+r.range(size)));
  beginAt=r.range(N-region+1);tempR=start*(.5+r.uni());
  anneal(s,r,min(stop,elapsed()+slice),.7);
  wins+=BEST_F>old+1.e-12;rounds++;
 }
 region=0;s=BEST;
}
int main(''')
s=s.replace('   double cutoff=.82;', '   double cutoff=atof(envs("CUT",".69"));')
s=s.replace('    w.apply(cur,rng,TL*.98);','''    w.apply(cur,rng,TL*atof(envs("BEAM",".795")));
    localize(cur,rng,TL*.98);''')
Path('research/sources/former_names/solver_v87.cpp').write_text(s)
i=s.index(' vector<pair<string,vector<int>>>seeds;',s.index('int main('))
s=s[:i]+'''
 initQ(13);State cur;vector<int>p(N);
 FILE*fin=fopen(getenv("FILE"),"r");
 for(int &x:p){if(fscanf(fin,"%d",&x)!=1)return 1;--x;}fclose(fin);
 if(!validOrder(p))return 2;
 cur.init(p);offerBest(cur);double start=cur.F();
 anneal(cur,rng,0,.7);
 if(N>=50)localize(cur,rng,elapsed()+TL);
 if(!validOrder(cur.p)||fullCost(cur.p)>B||fabs(scoreF(cur.p)-cur.F())>1.e-8)abort();
 printf("%d %d %.9f\\n",rounds,wins,(exp(cur.F())-exp(start))*100/U);
}
'''
Path('research/experiments/v87/probe.cpp').write_text(s)
