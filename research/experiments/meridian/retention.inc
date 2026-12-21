// Estimate which installed joins have support in alternative good routes.
// All quantities are computed on this input and the solutions seen so far.
static double retain(const State&s,int u,int v,double value,int freq){
 double rec=1./(.001+38*min(.01,s.invQG));
 double y=value*rec;
 double x=clamp(y-rec*(res[u]+bid[v]),-1.,1.);
 double z=y-rec*(purse.bas[u]+purse.bb[v]);
 double rep=relief.strength?rec*relief.rebate[u][v]:0.;
 double votes=freq/double(max(1,recent.count));
 double f=progress0;
 double q=(6.16-3.86*f)*x-.078*y-2.64*min(1.,tax[u][v]*rec)-3.62*max(0.,x)-.28*rep
          +(3.69-2.27*f)*votes+2.64*z-6.36*(weight[u][v]<-10.)+.69*isAnc(v,u)
          +5.13*max(0.,z)-.84-.45*f-.88*min(1.,temperature0*rec);
 if(keepMode&16){
  double self=(11.1-12.57*f)*x-.126*y-.602*min(1.,tax[u][v]*rec)-8.87*max(0.,x)
            -8.13*rep+(3.44+1.23*f)*votes+.78*z-7.5*(weight[u][v]<-10.)
            +.11*isAnc(v,u)+6.57*max(0.,z)-1.28+.97*f-.18*min(1.,temperature0*rec);
  q=.24*q+.76*self;
 }
 return q;
}
