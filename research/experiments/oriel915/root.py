from thin import *
def root(z=None,settings=None):
 z=z or lean()
 def v(n,val):return f'atoi(envs("{n}","{val}"))' if settings is None else str(settings.get(n,val))
 def d(n,val):return f'atof(envs("{n}","{val}"))' if settings is None else str(settings.get(n,val))
 z=one(z,'static bool chainStep(State&s,WindowPenalty&w,const Move&m,double room,double price,double pressure,int depth){','''static int hole=0;
template<bool root=false> static bool chainStep(State&s,WindowPenalty&w,const Move&m,double room,double price,double pressure,int depth){
 int cuts[3],g=root?hole:-1,v=0;
 oldKey[depth]={s.cost,s.Gi,s.Ei};
 if(!root){''')
 z=one(z,' int old=w.before(m);\n oldKey[depth]={s.cost,s.Gi,s.Ei};',' int old=w.before(m);')
 z=one(z,' int v=w.delta(s,m,old,no);',' v=w.delta(s,m,old,no);')
 z=one(z,' int cuts[3]={m.a,m.a+m.c+1-m.b,m.c+1};\n int g=-1;double low=1e5;', ' cuts[0]=m.a;cuts[1]=m.a+m.c+1-m.b;cuts[2]=m.c+1;\n double low=1e5;')
 z=one(z,' if(g>0){\n  int u=s.p[g-1]', ''' }else for(int j=0;j<3;j++)tails[depth][j]=-1;
 if(g>0){
  int u=s.p[g-1]''')
 z=one(z,' if(depth==prevDepth)retried=false;',' if(depth==prevDepth)retried=false;')
 z=one(z,' if(!root){\n if(depth==prevDepth)retried=false;', ' if(depth==prevDepth)retried=false;')
 z=one(z,' if(cell.when&&cell.key==index',' if(!root){\n if(cell.when&&cell.key==index')
 z=one(z,' unsigned index=memo.mark(s,m);', ' unsigned index=root?0:memo.mark(s,m);')
 z=one(z,'    if(L==m.a&&D-1==m.c&&C==cuts[1])continue;', '    if(!root&&L==m.a&&D-1==m.c&&C==cuts[1])continue;')
 z=one(z,' Move inv;inv.a=m.a;inv.c=m.c;inv.b=cuts[1];', ' if(root)return false;\n Move inv;inv.a=m.a;inv.c=m.c;inv.b=cuts[1];')
 z=one(z,'  extension=recovery/invT;', '''  extension=recovery/invT;
  if(soft&&fraction>.075&&int((rng.s>>23)&1023)<holeRate){
   uint64_t u=rng.next();
   int i=1+int(uint32_t(u)*uint64_t(N-1)>>32);
   if((holeMode&1)&&na&&int(u>>41&15)<5){
    int a=active[((u>>8&65535)*na)>>16];i=min(N-1,s.pos[a]+1);
   }else if((holeMode&2)&&BADN&&(u>>40&1)){
    int a=BADA[((u>>8&65535)*BADN)>>16];i=min(N-1,s.pos[a]+1);
   }
   if(holeMode&4){
    double weak=-1.e5;
    for(int k=0;k<holeSample;k++){
     int a=1+rng.range(N-1),x=s.p[a-1],y=s.p[a];
     uint32_t e=junction[x][y];
     double q=res[x]+bid[y]-(e&524287)*.001*s.invQG+(e>>19)*.000002;
     if(q>weak)weak=q,i=a;
    }
   }
   prevDepth=layers;hole=i;
   double coin=coins[(u>>52)&4095]/invT*holeTemp;
   if(chainStep<true>(s,win,Move{},coin,price,pressure,prevDepth)){
    tide.record(s);++accepted;if(!win.total)offerBest(s);
   }
   continue;
  }''')
 z=one(z,' const double curve=',f''' const int holeMode={v('MODE',3)},holeRate={v('RATE',24)},holeSample={v('SAMP',4)};
 const double holeTemp={d('HT',1.)};
 const double curve=''')
 return z
if __name__=='__main__':build('root',trial(root()))
