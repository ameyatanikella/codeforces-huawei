// During measurement only. A working state can still have unpaid window
// charges. Compute its true objective without changing the incumbent.
struct Excursion {
 struct Slice {
  int n=0,paid=0;
  double gross=0,net=0,legal=0,charge=0,heat=0;
 } p[5];
 void take(const State&s,double f,int debt,double pressure,double temp){
  if(f<.02||f>=.975)return;
  auto& a=p[(f>=.32)+(f>=.55)+(f>=.76)+(f>=.90)];
  double v=100.*exp(s.F())/U;
  a.n++;a.paid+=!debt;
  a.gross+=v;a.net+=v*exp(-pressure*debt);
  a.legal+=labProgress.points();a.charge+=pressure*debt;a.heat+=temp;
 }
 void show()const{
  for(auto& a:p)fprintf(stderr,"excursion %d %d %.11g %.11g %.11g %.11g %.11g\n",a.n,a.paid,a.gross,a.net,a.legal,a.charge,a.heat);
 }
} excursion;
