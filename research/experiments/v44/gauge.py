"""Effect of local acceptance temperatures that depend on variances of each job."""
from profile import b,base
from branch import counts
from local_heat import modify
def make(s,par=None):
 opts=dict(MOM=.24,BEG=.16,END=.967,A=.28,B=.0,F=0,G=4,MAX=1.7,ARM=0)
 names=''
 def v(k):
  nonlocal names
  if par is not None:return str(par.get(k,opts[k]))
  n='z44'+k;d=opts[k]
  if n+'=' not in names:names+='static const '+('int 'if type(d)is int else 'double ')+n+'='+('atoi' if type(d)is int else 'atof')+'(envs("G_'+k+'","'+str(d)+'"));\n'
  return n
 t=modify(s,dict(STRENGTH=-.28))
 i=t.index('struct LocalBath');j=t.index('struct Flow{',i)
 code='''
struct Gauge{
 double x[2][505]={},degree[505],prob[505];
 bool live=false;
 void record(const State&s,int u,int v,int old,int used,int distance){
  auto stat=[&](int k){
   if(k==0)return double(v!=old);
   if(k==1)return distance/12.;
   if(k==2)return double(used);
   if(k==3)return trust[u]/16.;
   if(k==4)return v<N?(res[u]+bid[v]-sv(u,v)*s.invQG+.002*rv(u,v))/scal:0.;
   if(k==5)return v<N?rv(u,v):0.;
   if(k==6)return min(2.,abs(double(O[u]*s.PP[N]-PIN[u]*s.PO[N]))*INV_B/(N*scal)*30);
   if(k==7)return min(16,min(s.pos[u]-lo[u],hi[u]-s.pos[u]))/16.;
   if(k==8)return v<N?sv(u,v)/100.:0.;
   if(k==9)return v<N?(v!=old?(used?1.:.25):0.):0.;
   if(k==10)return double(min(10,int(pred[u].size()+succ[u].size())))/10.;
   if(k==11)return v<N?double(min(16,coalFwd[u]))/16.:0.;
   return double(hi[u]-lo[u])/N;
  };
  x[0][u]+=(stat('''+v('F')+''')-x[0][u])*'''+v('MOM')+''';
  if('''+v('B')+'''!=0)x[1][u]+=(stat('''+v('G')+''')-x[1][u])*'''+v('MOM')+''';
 }
 void update(double t){
  live=t>='''+v('BEG')+'''&&t<'''+v('END')+''';
  if(!live)return;
  for(int i=0;i<2;++i){
   if(i&&'''+v('B')+'''==0)break;
   double mid=0,q=0;
   for(int u=0;u<N;u++)mid+=x[i][u],q+=x[i][u]*x[i][u];
   mid/=N;double den=1./sqrt(max(.0064,q/N-mid*mid));
   for(int u=0;u<N;u++){
    double z=clamp((x[i][u]-mid)*den,-'''+v('MAX')+','+v('MAX')+''');
    if(!i)prob[u]=1+z*'''+v('A')+''';else prob[u]+=z*'''+v('B')+''';
   }
  }
  for(int u=0;u<N;u++)prob[u]=clamp(prob[u],.45,1.95);
 }
 double factor(const State&s,const Move&m)const{
  if(!live||m.type)return 1.;
  double a=prob[s.p[m.b-1]],b=prob[s.p[m.c]],c=m.a?prob[s.p[m.a-1]]:1.;
  if('''+v('ARM')+'''==1)return a;
  if('''+v('ARM')+'''==2)return min(a,min(b,c));
  if('''+v('ARM')+'''==3)return max(a,max(b,c));
  return (a+c+b)*(1./3.);
 }
} local;
'''
 t=t[:i]+names+code+t[j:]
 return t.replace('local.record(u,v,prev[u],!(row&h),min(12,abs(place[u]-k)));','local.record(s,u,v,prev[u],!(row&h),min(12,abs(place[u]-k)));')
if __name__=='__main__':(b/'gauge.cpp').write_text(make(counts(base())))
