// Sample the continuation *before* applying it, then label it at return.
// The data are collected only by the offline development instrument.
struct Example{
 using Clock=chrono::steady_clock;
 Clock::time_point mark;
 inline static int examples=0;
 inline static RNG r{99133711};
 inline static FILE *out=nullptr;
 inline static double frac,temperature;
 const State&s;const WindowPenalty&w;
 bool keep,paid=false;
 int at=0;
 float f[80];
 double base,price,pres;
 void add(double v){f[at++]=v;}
 void arc(int x,int y,bool newArc,double*arr,int k){
  unsigned q=junction[x][y];
  double z=(q&524287)*.001*s.invQG-(q>>19)*.000002;
  arr[k]=(x==N||y==N)?0.:(res[x]+bid[y]-z)/scal;
 }
 Example(const State&s,const WindowPenalty&w,const Move&m,double room,double pr,double pressure,int depth):s(s),w(w),price(pr),pres(pressure){
  keep=out&&!(r.next()&63);
  if(!keep)return;
  base=s.F()-s.cost*(price-1.)*INV_B-w.total*pres;
  int a=m.a,b=m.b,c=m.c+1;
  int x=a?s.p[a-1]:N,y=s.p[b-1],z=s.p[c-1],u=s.p[a],v=s.p[b],t=c<N?s.p[c]:N;
  double alpha[3],old[3];
  arc(x,v,true,alpha,0);arc(y,t,true,alpha,1);arc(z,u,true,alpha,2);
  arc(x,u,false,old,0);arc(y,v,false,old,1);arc(z,t,false,old,2);
  int wh=max_element(alpha,alpha+3)-alpha;
  int i=wh==0?x:wh==1?y:z,j=wh==0?v:wh==1?t:u;
  sort(alpha,alpha+3);sort(old,old+3);
  double dc=m.dC*price*INV_B/scal,dg=m.dGi*.001*s.invQG/scal,de=m.dEi*2.e-6/scal;
  double bonus=relief.add(s,m)/scal;
  int prev=w.before(m),p=w.delta(s,m,prev,[](int){return false;});
  add(frac);add(prevDepth-depth);add(temperature);add(pressure/scal);
  add(room/scal);add(bonus);add(dg);add(de);add(dc);
  add(min(10.,(B-s.cost-m.dC)*INV_B/scal));
  add(p==w.forbidden?100.:p*pressure/scal);add(prev*pressure/scal);
  for(double x:old)add(x);
  for(double x:alpha)add(x);
  add(wh);add(min(b-a,c-b));add(max(b-a,c-b));
  add(w.freeAll);add(b-a<c-b);add(x==N||t==N);
  add(mirrored);add(chronicle.active);add(trust[z]/16.);
  add(trust[y]/16.);add(x==N?0.:trust[x]/16.);
  add(i==N?0.:trust[i]/16.);
  add(i==N||j==N?0.:min(hi[j]-lo[j],hi[i]-lo[i]));
  add(i==N||j==N?0.:int(succ[i].size()+pred[j].size()));
  add(i==N||j==N?0.:tax[i][j]/scal);
  add(scal);add(N);add(w.total);
  // The original search credit and the uncredited surplus.
  add(room/scal-min(100.,p*pressure/scal));add(room/scal+min(pruneR,weightR*alpha[2])-min(100.,p*pressure/scal));
  mark=Clock::now();
 }
 bool success(){paid=true;return true;}
 ~Example(){
  if(!keep)return;
  double time0=chrono::duration<double>(Clock::now()-mark).count();
  double done=s.F()-s.cost*(price-1.)*INV_B-w.total*pres;
  add(paid);add(paid?(done-base)/scal:0.);
  add(min(1000.,time0*1e6));
  if(at!=41)abort();
  fwrite(f,sizeof(float),at,out);examples++;
 }
};
