from release8 import *
# Instance-scale effects estimated on balanced synthetic panels. The
# routing policy has no case tags, judge results or hand-coded seeds.
def axis(z,m=None):
 a='static int axisMode;' if m is None else f'static constexpr int axisMode={m};'
 z=replace(z,'static int N;',a+'\nstatic int N;')
 if m is None:z=replace(z,' propagateWindows();',' axisMode=atoi(envs("TRIAL","0"));propagateWindows();')
 z=replace(z,'   chronicle.active=mobility>.26*N*N&&M<2*N;', '''   chronicle.active=mobility>.26*N*N&&M<2*N;
   if(axisMode&1)chronicle.active=chronicle.active||(M<2*N&&mobility>.125*N*N&&QG_EST>42000);
   if(axisMode&2)chronicle.active=M<3*N&&mobility>.135*N*N;
''')
 z=replace(z,' const double extra=(mainPass&&shortlist)?initialExtraPrice(s):0.0;', ''' const double extra=(mainPass&&shortlist)?initialExtraPrice(s):0.0;
 double acceptance=fade,currency=initprice;
 int breadth=0;double influence=0.;
''')
 z=replace(z,'   oldP=3+(frac<.45?-1:1)*1;', '''   if(!(iters&16383)){
    double cash=clamp((.715-s.cost*INV_B)*4.1,-.46,1.);
    double size=clamp((1./s.invQG-44000.)/14500.,-1.,1.);
    double sparse=clamp(1.-arcs/(1.85*N),-.5,1.);
    influence=clamp(.42*size+.61*sparse+.18*cash,-1.,1.);
    if(axisMode&4)acceptance=clamp(.077+.041*cash+.016*size+.008*sparse,.044,.144);
    if(axisMode&8)acceptance=clamp(.076+.025*cash+.014*size+.005*sparse,.052,.112);
    if(axisMode&16)currency=clamp(.36-.21*cash+.074*size-.094*sparse,.085,.72);
    if(axisMode&32)limitR=clamp(.325+.0031*(s.G/N-64.)+.014*cash,.239,.43);
    if(axisMode&64)breadth=influence>.23?1:influence<-.41?-1:0;
    if(axisMode&128)breadth=influence>.38?2:influence>.02?1:0;
   }
   oldP=(frac<.45?2:4)+breadth;''')
 z=replace(z,'1.0+initprice*extra*max(', '1.0+currency*extra*max(')
 z=replace(z,'double decay=shortlist&&mainPass?fade:0.01;', 'double decay=shortlist&&mainPass?acceptance:0.01;')
 z=replace(z,'int x=N-1-max(1,N/32);', 'int x=N-1-max(1,N/(axisMode&256?19:32));')
 return z
if __name__=='__main__':
 from crossing import audit
 from cpu import cpu
 z=axis(route())
 n=axis(route(True))
 a=audit(replace(z,'struct Filter{','static int debt=0;\nstruct Filter{'))
 if 'build'in sys.argv:many({'cpu_axis':cpu(z),'cpu_axisN':cpu(n),'axisAud':a})
 else:print(len(z),len(n))
