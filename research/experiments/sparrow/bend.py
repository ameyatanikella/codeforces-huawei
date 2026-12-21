from shrike import *
def bend(z):
 z=z.replace('static bool retried;', '''// Defer a legal closure if another branch could finish with better
// total gain. Each pending closure remains a fallback on backtracking.
struct Bend{
 int mode=0;
 double credit=1,stage=0,from=.21,stop=.979;
 long long starts=0,calls=0,passed=0,closed=0,extended=0,accepted=0,tries=0;
 void init(){
  mode=atoi(envs("MODE","0"));
  credit=mode&1?.42:mode&2?.86:1.;
  from=mode&4?.04:mode&8?.46:mode&16?.72:.21;
 }
 void show(long a,long b){fprintf(stderr,"bend %ld %ld %lld %lld %lld %lld %lld %lld %lld\\n",a,b,starts,calls,passed,closed,extended,accepted,tries);}
} bend;
static bool retried;''')
 z=z.replace(' const double curve=0.11,',' bend.init();\n const double curve=0.11,')
 z=z.replace('   double frac=(t-start)*invDur;fraction=frac;', '''   double frac=(t-start)*invDur;fraction=frac;bend.stage=frac;''')
 z=z.replace(' if(depth==prevDepth)retried=false;', ''' ++bend.calls;
 if(depth==prevDepth)retried=false,++bend.starts;''')
 z=z.replace('  Move more,backup;int arg1=N,arg2=N;', '''  Move more,backup;int arg1=N,arg2=N;
  Move close; double secured=0.;int fee=0,attempts=0;
  bool active=bend.stage>=bend.from&&bend.stage<bend.stop;
  if((bend.mode&32)&&depth<prevDepth)active=false;
  if((bend.mode&64)&&depth==prevDepth)active=false;
  if((bend.mode&128)&&((bend.starts&3)>0))active=false;
  if((bend.mode&256)&&((bend.starts&1)>0))active=false;''')
 before='''    turn(s,w,h,p);return true;'''
 assert z.count(before)==1
 z=z.replace(before,'''    ++bend.passed;
    if(!active){turn(s,w,h,p);return true;}
    if(gain>secured){secured=gain;close=h;fee=p;}
    if((bend.mode&512)&&gain>1.25*extension){turn(s,w,h,p);return true;}
    ++attempts;
    if(!depth||(bend.mode&1024)){bound=secured;continue;}''')
 z=z.replace('   if(chainStep(s,w,more,remain,price,pressure,depth-1)){return true;}', '''   if(secured>0)++bend.tries;
   if(chainStep(s,w,more,remain-bend.credit*secured,price,pressure,depth-1)){
    if(secured>0)++bend.extended;
    return true;
   }''')
 z=z.replace('   if(backup.b&&!retried){','''   if(backup.b&&!retried&&(!secured||(bend.mode&2048))){''')
 z=z.replace('if(chainStep(s,w,backup,credit,price,pressure,depth-1)){return true;}','if(chainStep(s,w,backup,credit-bend.credit*secured,price,pressure,depth-1)){return true;}')
 z=z.replace('''  if(more.b){''', '''  if(more.b&&(!secured||best>secured+scal*(bend.mode&4096?.26:bend.mode&8192?.04:.12))){''')
 z=z.replace('  }\n }\n Move inv;inv.a=m.a;inv.c=m.c;inv.b=cuts[1];','''  }
  if(close.b){
   ++bend.closed;turn(s,w,close,fee);return true;
  }
 }
 Move inv;inv.a=m.a;inv.c=m.c;inv.b=cuts[1];''')
 z=z.replace('   int z=limit==n?', '''   if(attempts&&((bend.mode&16384)||((bend.mode&32768)&&attempts>=2)))break;
   int z=limit==n?''')
 z=z.replace('  if(more.b&&','  if(depth&&more.b&&')
 z=z.replace(' purse.reset();closeWindows();',' bend.show(iters,accepted);purse.reset();closeWindows();')
 assert 'if(close.b)' in z and 'bend.extended' in z and 'depth&&more.b' in z
 return z
if __name__=='__main__':
 (b/'bend.cpp').write_text(bend(efficient(hawk())))
 (b/'archer.cpp').write_text(bend(kestrel()))
