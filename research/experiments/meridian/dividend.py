from release8 import *
def dividend(z,m=None):
 # A score gain objective and an alternative probability-of-positive
 # objective, both trained on late samples from 52 synthetic inputs.
 dec='static int payMode;'if m is None else f'static constexpr int payMode={m};'
 z=replace(z,'struct Filter{',dec+'\nstruct Filter{')
 if m is None:z=replace(z,' propagateWindows();', ' payMode=atoi(envs("TRIAL","0"));propagateWindows();')
 z=replace(z,'   double adjusted=h;', '   double adjusted=h,other=g;')
 z=replace(z,'    adjusted=max({d0-back(a-1,b),d1-back(b-1,c),d2-back(c-1,a)});','''    double d=d0-back(a-1,b),e=d1-back(b-1,c),f=d2-back(c-1,a);
    adjusted=max({d,e,f});other=d+e+f-adjusted-min({d,e,f});''')
 z=replace(z,'   key+=.33*(merit-.95-key);','''   key+=.33*(merit-.95-key);
   double phase=clamp((frac-(payMode&1?.19:payMode&2?.72:.455))*5.,0.,1.);
   if(phase>0){
    double money=m.dC*price*INV_B/scal;
    double weak=max({p0,p1,p2});
    double taboo=tick-dead[s.p[a]][s.p[c-1]]<timeoutR;
    double prospect=-.317*q+.241*h-.211*g+1.003*weak-.51*adjusted-.572*other
                -.403*money-.284*tip-.045*taboo+.009*(c-a<=4);
    if(payMode&16){
     prospect=.392*q-.677*h-.464*g+1.483*weak+1.051*adjusted-.934*other
             -.468*bump/scal-.332*money+.447*tip-.05*taboo+.139*(c-a<=4)+.049*(b-a==1||c-b==1);
    }else if(payMode&32){
     prospect=-.254*q+.084*h-.303*g+1.085*weak-.306*adjusted-.48*other-.368*money-.156*tip-.045*taboo;
    }
    double ratio=payMode&4?.28:payMode&8?.88:.552;
    key+=phase*ratio*(prospect-1.15-key);
   }''')
 z=replace(z,'  boundary=clamp(boundary+.0022*(accept-(.72*(.45+frac))*paid),', '''  double effort=.72*(.45+frac);
  if(frac>.55){
   if(payMode&64)effort*=1.-1.34*(frac-.55);
   if(payMode&128)effort*=1.+.97*(frac-.55);
  }
  boundary=clamp(boundary+.0022*(accept-effort*paid),''')
 z=replace(z,'   layers=frac<.44?12:12;', '''   layers=(payMode&256)&&frac>=.56?(frac<.82?8:5):12;
   if(payMode&512)recovery=max(1.06,1.63-1.5*max(0.,frac-.6));''')
 return z
if __name__=='__main__':
 from cpu import cpu
 from crossing import audit
 z=dividend(route())
 n=dividend(route(True))
 a=audit(replace(z,'struct Filter{','static int debt=0;\nstruct Filter{'))
 if 'build'in sys.argv:many({'cpu_dividend':cpu(z),'cpu_dividendN':cpu(n),'dividendAud':a})
 else:print(len(z),len(n))
