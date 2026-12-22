from pathlib import Path
s=Path('hyb3b.cpp').read_text().replace('static double weightR,limitR,pruneR,scal;','static double weightR,limitR,pruneR;')
s=s.replace('static int multiK,nShift;', '''static double scal;
static int hinge=atoi(envs("TUNE","1"));
static int multiK,nShift;''')
s=s.replace(' int kept=-1;\n for(int t=0;t<multiK;t++){',''' int kept=-1;
 // A negative rotation can be a good first leg if a single broken edge
 // explains most of the loss. Only use the estimate for selecting the leg.
 bool open=hinge&&((a>>31&7)<(hinge==1?2:hinge==2?5:8));
 double limit=open?-.22*scal:0.,rank=limit;
 for(int t=0;t<multiK;t++){''')
s=s.replace('''  if(z>best){
   best=z;carry=coin;kept=w;m.dGi=dg;m.dEi=dr;
   break;
  }''','''  if(z>0){
   carry=coin;kept=w;m.dGi=dg;m.dEi=dr;
   break;
  }
  if(open&&z+1.4*scal>rank){
   auto defect=[&](int i,int j){
    if(i==N||j==N)return 0.;
    auto e=junction[i][j];
    return res[i]+bid[j]-(e&524287)*scale+(e>>19)*2e-6;
   };
   double pot=z+min(1.4*scal,.89*max(defect(y,d),defect(o,x)));
   if(pot>rank){rank=pot;carry=coin;kept=w;m.dGi=dg;m.dEi=dr;}
  }''')
s=s.replace('if(shortlist&&iters%GRate==0){','if(shortlist&&iters%GRate==0){')
Path('hinge23.cpp').write_text(s)
