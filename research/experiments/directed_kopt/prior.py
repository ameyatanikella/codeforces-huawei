from rankrelease import *
def potential():
 z=predict.build([float(f) for f in (k/'coefs.txt').read_text().split()])
 def sub(a,b,n=1):
  nonlocal z
  assert z.count(a)==n,(a,z.count(a));z=z.replace(a,b)
 sub('struct Forecast{', '''// Compute an extra charge for edges supported by a second objective:
// likelihood of surviving the remainder of a search. Exclude the current
// successor when setting the row prices, and let the charge expire.
struct Forecast{
 int test=0;
 float prior[505][505]={};''')
 sub('  ++calls;enabled=true;spent+=elapsed()-t0;', '''  if(test){
   for(int u=0;u<N;u++){
    float first=-1e8,second=-1e8;
    for(int v=0;v<N;v++){
     if(weight[u][v]<-1.e3){prior[u][v]=-12;continue;}
     double val=model[u][v];
     double sig=r.current(s,u,v);
     if(test&16)val=-r.alpha.gap[u][v]*7.-r.alpha.price(u,v);
     if(test&4)val-=5.*sig;
     if(test&128)val-=8.*sig;
     prior[u][v]=val;
     if(v==r.b[u])continue;
     if(val>first)second=first,first=val;
     else if(val>second)second=val;
    }
    if(second<-1e6)second=first;
    for(int v=0;v<N;v++){
     double f=prior[u][v]-.5*(first+second);
     if(v==r.b[u]&&!(test&8))f=0;
     prior[u][v]=r.unit*clamp(.22*f,-.8,.6);
    }
   }
  }
  ++calls;enabled=true;spent+=elapsed()-t0;''')
 sub('  for(int u=0;u<N;u++)for(int v=0;v<N;v++)\n   rebate[u][v]=float(strength*clamp(risk(u,v)-hurdle,0.,limit));','''  auto&model=forecast;
  unsigned opt=model.test;
  double strength0=opt&1?.23:opt&2?.45:.105;
  if(opt&32)strength0=-strength0;
  // Set the end of the charge by the current cooling stage.
  double gain=(opt&64?clamp((frac-.28)*5.,0.,1.):1.)*strength0*clamp(((opt&256?.9:.71)-frac)*6.,0.,1.);
  for(int u=0;u<N;u++)for(int v=0;v<N;v++)
   rebate[u][v]=float(strength*clamp(risk(u,v)-hurdle,0.,limit)+(opt?gain*model.prior[u][v]:0.));''')
 sub(' forecast.method=atoi(envs("STUDY","0"));',''' forecast.test=atoi(envs("STUDY","0"));
 forecast.method=264+((forecast.test&512)?512:0);''')
 return z
if __name__=='__main__':
 n='lkprior'
 write(n,potential());cc(n)
 arms=[n+':'+str(i)for i in [0,1,2,4,5,8,9,16,17,32,33,36,37,65,129,132,257,513,517]]
 trial('lkprior_a','arena3',0,arms+['judge403035776','pathlk07'],2.41,53017)
 report(['lkprior_a'])
