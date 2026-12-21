from release7 import *
def retention(z,m=None):
 mode='static int keepMode;'if m is None else f'static constexpr int keepMode={m};'
 z=replace(z,'struct LinkHistory{',mode+'''
static double progress0,temperature0;
static double retain(const State&,int,int,double,int);
struct LinkHistory{''')
 if m is None:z=replace(z,' propagateWindows();',' keepMode=atoi(envs("TRIAL","0"));propagateWindows();')
 z=replace(z,'static void anneal(', (D/'retention.inc').read_text()+'\nstatic void anneal(')
 z=replace(z,'   oldP=', '   progress0=frac;temperature0=1./invT;\n   oldP=')
 z=replace(z,'  key[n++]={\n   v-max(v,BESTV[a])-gammaX*bid[b],a\n  }\n  ;','''  double best=v-max(v,BESTV[a])-gammaX*bid[b];
  if(!(keepMode&1)&&recent.count>=4){
   int count=0;
   for(int j=0;j<recent.count;j++)count+=recent.next[a][j]==b;
   double q=retain(s,a,b,v,count);
   if(keepMode&32)q+=min(2.,abs(q+.5));
   best=(keepMode&64?.65:.14)*best+.23*(.001+38*min(.01,s.invQG))*q;
  }
  key[n++]={best,a};''')
 z=replace(z,'  trust[a]=freq;', '''  double q=0;
  if((keepMode&14)&&recent.count>=4){
   q=clamp(retain(s,a,b,ev[i],freq),-4.,4.);
   if(keepMode&2)ev[i]+=(.001+38*s.invQG)*(.18*q);
   if(keepMode&4)freq=clamp(int(9.5+q*2.18),0,16);
  }
  trust[a]=freq;''')
 z=replace(z,' BADN=max(1,min(n,N/10));', ' BADN=max(1,min(n,N/(keepMode&128?5:10)));')
 z=replace(z,'rare=13;activeP=4;', 'rare=keepMode&8?10:13;activeP=keepMode&8?7:4;')
 return z
if __name__=='__main__':
 from crossing import audit
 from cpu import cpu
 z=retention(route())
 a=audit(replace(z,'struct Filter{','static int debt=0;\nstruct Filter{'))
 n=retention(route(True))
 if 'build' in sys.argv:many({'retentionAud':a,'cpu_retention':cpu(z),'cpu_retentionN':cpu(n)})
 else:print(len(z),len(n))
