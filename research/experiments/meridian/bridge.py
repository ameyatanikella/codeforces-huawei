from build import *
def bridge(z,mode=None):
 z=replace(z,' if(w.freeAll){applyMove(s,m);return;}', ' if(w.freeAll){applyMove(s,m);return;}\n if(m.type==2){applyMove(s,m);w.update(s,m,diff);return;}')
 z=replace(z,'static int tails[24][3],heads[24][3];','static int tails[24][4],heads[24][4];')
 z=replace(z,'unsigned index=memo.mark(s,m);','unsigned index=memo.mark(s,m)^(unsigned(m.j)*0x773c89dbu);')
 z=replace(z,'int cuts[3]={m.a,m.a+m.c+1-m.b,m.c+1};','''int cuts[4]={m.a,m.a+m.c+1-m.b,m.c+1,-1};
 if(m.type==2)cuts[1]=m.a+m.c+1-m.j,cuts[3]=m.a+m.c+1-m.b;''')
 z=replace(z,'for(int t=0;t<3;t++){\n  int k=cuts[t];','for(int t=0;t<4;t++){\n  int k=cuts[t];')
 z=replace(z,'k<=prevDepth;k++)for(int j=0;j<3;j++)','k<=prevDepth;k++)for(int j=0;j<4;j++)')
 z=replace(z,' turn(s,w,inv,-v);cell=', ' if(m.type==2)inv.type=2,inv.j=cuts[3];\n turn(s,w,inv,-v);cell=')
 z=replace(z,'// Track connections that persist',(D/'bridge.inc').read_text()+'\n// Track connections that persist')
 z=replace(z,' if(shortlist)initQ(shortlist);',''' if(shortlist)initQ(shortlist);
 bridgeMode=POLICY;bridgeStart=(bridgeMode&32)?.18:.39;
 evalCount=(bridgeMode&2)?18:8;'''.replace('POLICY',str(mode) if mode is not None else 'atoi(envs("TRIAL","0"))'))
 z=replace(z,'  extension=recovery/invT;\n  Move m;', '''  extension=recovery/invT;
  if(soft&&fraction>=bridgeStart&&!(iters&((bridgeMode&64)?7:31))){
   if(bridge(s,win,rng,invT,price,pressure)){
    tide.record(s);++accepted;if(!win.total)offerBest(s);
   }
  }
  Move m;''')
 z=z.replace('fade=.058','fade=.075').replace('limitR=.50','limitR=.34')
 return z
def auditMove(z):
 # Every rotation performed by the recursive routine (including an undo).
 i=z.index('static inline void turn(State&')
 j=z.index('struct Chronicle',i)
 z=z[:i]+z[i:j].replace('void turn(', 'void originalTurn(')+r'''
static int checked;
static void turn(State&s,WindowPenalty&w,const Move&m,int d){
 originalTurn(s,w,m,d);
 if(m.type!=2&&(checked%7||checked>10000))return;
 if(m.type==2)++checked;
 ll g,e;fullGEi(s.p,g,e);
 if(s.cost!=fullCost(s.p)||s.Gi!=g||s.Ei!=e)abort();
 ll po=0,pp=0;int charge=0;
 for(int k=0;k<N;k++){
  int u=s.p[k];if(s.pos[u]!=k||s.PP[k]!=pp||s.PO[k]!=po)abort();
  po+=O[u];pp+=PIN[u];charge+=w.distance(u,k)*w.multiplier[u];
  if(w.total&&w.prefix[k+1]!=charge)abort();
  for(int v:succ[u])if(s.pos[v]<=k)abort();
 }
 if(w.total!=charge)abort();
}
'''+z[j:]
 z=replace(z,' fputs(buf.c_str(),stdout);',' fprintf(stderr,"checked %d\\n",checked);fputs(buf.c_str(),stdout);')
 return z
if __name__=='__main__':
 z=bridge(kagu())
 if len(sys.argv)>1:many({'bridge':z,'bridgeAud':auditMove(z)})
 else:print(len(z))
