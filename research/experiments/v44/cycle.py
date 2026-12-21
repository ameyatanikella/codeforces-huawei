"""One annealing path. For a short span, focus thermal motion in one interval,
then compare the best point of this excursion at the unmodified prices."""
from profile import b,base
from branch import counts
def change(s,config=None):
 pars=dict(BEGIN=.42,END=.965,SPAN=54,LEN=2048,FREQ=8192,BIAS=6,PEAK=1.93,NEAR=.6,RETURN=.9,PAST=2,REP=7)
 def val(k):return 'H'+k if config is None else str(config.get(k,pars[k]))
 values='' if config is not None else ''.join('static const '+('int 'if type(y)is int else 'double ')+'H'+k+'='+('atoi'if type(y)is int else 'atof')+'(envs("H_'+k+'","'+str(y)+'"));\n' for k,y in pars.items())
 def sub(a,c):
  nonlocal s
  assert s.count(a)==1,a
  for k in pars:c=c.replace('$'+k,val(k))
  s=s.replace(a,c)
 sub('static int oldP=2,',values+'''static int center44=-1,left44,width44;
static int oldP=2,''')
 for key,ref in [('r',' int x=s.pos[u],e=tableQ[u][(r>>35)&31];'),('a',' int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;')]:
  sub(ref,(''' if(center44>=0)u=s.p[left44+int((uint64_t(uint32_t(WORD))*width44)>>32)];
'''+ref).replace('WORD',key))
 sub(' double nextMerge=.625;', ''' double nextMerge=.625;
 State hold44;double base44=0,allow44=0;
 int phase44=0,step44=0;
 auto value44=[&](){return s.F()-(price-1.)*s.cost*INV_B-pressure*win.total;};
 auto commit44=[&](){
  if(value44()<base44-allow44){
   s=hold44;win.total=0;
   if(!win.freeAll){
    win.init(s);
    for(int k=0;k<N;k++)win.prefix[k+1]=win.prefix[k]+win.D[k];
    win.total=win.prefix[N];
   }
  }
  center44=-1;oldP=4;phase44=0;
 };''')
 sub('   if(soft&&dual.mode','''   if(center44>=0&&(!soft||frac>=stopsoft||phase44>=$LEN))commit44();
   if(soft&&dual.mode''')
 # Retain adaptive temperature feedback only for the whole walk.
 sub('    double rate=(accepted-last)/8192.0;', '''    double rate=(accepted-last)/8192.0;''')
 sub('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft&&frac>=$BEGIN&&frac<$END&&(iters&($FREQ-1))==0&&center44<0){
    int width=min(N,$SPAN);
    center44=BADN&&rng.range(16)<$BIAS?s.pos[BADA[rng.range(BADN)]]:rng.range(N);
    left44=clamp(center44-width/2,0,N-width);width44=width;
    phase44=0;oldP=$PAST;
    hold44=s;base44=value44();
    allow44=$RETURN*coins[rng.next()&4095]/invT;
   }
   if(center44>=0){
    double z=double(phase44)/$LEN;
    invT/=($PEAK*pow($NEAR/$PEAK,z));
    phase44+=256;
   }''')
 sub('  extension=recovery/invT;', '''  if(center44>=0&&!(iters&31)){
   double q=value44();
   if(q>base44){base44=q;hold44=s;++x44;}
  }
  extension=recovery/invT;''')
 sub('  }else if(shortlist && int((rng.s>>60))<mode+fq){','  }else if(shortlist && (center44>=0||int((rng.s>>60))<mode+fq)){')
 sub(' closeWindows();\n fprintf(stderr,"stats ', ' if(center44>=0)commit44();\n closeWindows();\n fprintf(stderr,"stats ') if 'stats %lld' in s else sub(' closeWindows();\n offerBest(s);',' if(center44>=0)commit44();\n closeWindows();\n offerBest(s);')
 if config is not None:s=s.replace('hold44=s;++x44;', 'hold44=s;')
 return s.replace('phase44=0,step44=0;','phase44=0;')
if __name__=='__main__':(b/'cycle.cpp').write_text(change(counts(base())))
