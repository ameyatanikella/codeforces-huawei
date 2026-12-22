"""A gap is cheap to break when the live evidence for its survival is weak.
Carry likely consecutive blocks through both the initial offer and later
rotations in a chain. All scores and constraints use the exact moves."""
from workshop import *
from aperture import stem,variables
def coef(k):
 a=[list(map(float,r.split()[3:]))for r in (d/'aperture_fit.txt').read_text().splitlines()if r.startswith('fit ')and int(r.split()[2])==k]
 assert len(a)==2 and all(len(x)==24 for x in a)
 return [sum(v)/2 for v in zip(*a)]
def solver(z,m=None):
 live=m is None
 def add(a,t,c=1):
  nonlocal z
  assert z.count(a)==c,(a,z.count(a));z=z.replace(a,t)
 h='static int coalFwd[505],coalBwd[505];'
 head='static int brace; static ll onBeam,closes,changedGap,checkGap,protectedLinks,available;\n'if live else f'static constexpr int brace={m};\n'
 if live or m&3:
  def fit(k):
   z=coef(k)
   return '+'.join('(%s)*(%s)'%(format(v,'.7g'),x)for v,x in zip(z,variables)if v)
  body=stem[:stem.index(' double q,unit;')].split('struct Aperture{')[0].replace('static double lensTime;','')+'struct BlockRank{'+stem[stem.index(' double q,unit;'):stem.index('  Row r;')]
  body=body.replace(' Row features',' double value')
  body=body.replace('  int k=0;', '  if((brace&3)==1)return '+fit(1)+';\n  int k=0;')
  body=body.replace('  double wins=0,', '  if((brace&3)==2)return '+fit(4)+';\n  double wins=0,')
  body+='  return '+fit(5)+';\n }\n} rankBlocks;\n'
  head+=body
  add(' static double ev[505],tmp[505];',' static double ev[505],tmp[505];\n rankBlocks.start(s);')
  add('  tmp[i]=ev[i];','''  if(brace&3)ev[i]=rankBlocks.value(s,i,freq);
  tmp[i]=ev[i];''')
 add(h,h+'\n'+head)
 if live:
  add(' propagateWindows();',' propagateWindows();brace=atoi(envs("MODE","0"));')
  add('purse.reset();closeWindows();','''fprintf(stderr,"brace %ld %ld %lld %lld %lld %lld %lld %lld\\n",iters,accepted,onBeam,closes,changedGap,checkGap,protectedLinks,available);purse.reset();closeWindows();''')
  add('   chance=frac<.42?10:11;', '   chance=brace&64?(frac<.42?13:14):frac<.42?10:11;')
  add('GAP=6;coalP=6;','GAP=6;coalP=brace&128?8:6;')
 elif m&64:add('   chance=frac<.42?10:11;', '   chance=frac<.42?13:14;')
 if not live and m&128:add('GAP=6;coalP=6;','GAP=6;coalP=8;')
 if live or m&4:
  add(' int start=0;\n for(int i=0;i<N;++i){\n  if(i+1==N||ev[i]<thr', ''' if(brace&4){
  na=0;for(int i=0;i<N;i++)if(i+1==N||ev[i]<thr)active[na++]=s.p[i];
 }
 int start=0;
 for(int i=0;i<N;++i){
  if(i+1==N||ev[i]<thr''')
 add(' int qidx=((N-1)*58)/100;', ' int qidx=((N-1)*(brace&256?44:brace&512?71:58))/100;')
 if live or m&8:
  # Enumerate whole nearby chains instead of cutting through them.
  a='  int w=k+(side?t:-t);'
  add(' int kept=-1;\n for(int t=0;t<multiK;t++){',' int kept=-1,scanGap=k;\n for(int t=0;t<multiK;t++){')
  add(a,a+'''
  if((brace&8)&&t){
   if(side&&scanGap<mx)scanGap+=coalFwd[s.p[scanGap]];
   else if(!side&&scanGap>mn)scanGap-=coalBwd[s.p[scanGap-1]];
   else scanGap=side?mx+1:mn-1;
   if(scanGap>=mn&&scanGap<=mx)w=scanGap;
   TRACE
  }'''.replace('TRACE','onBeam+=w!=k+(side?t:-t);' if live else ''))
 if live or m&48:
  a='   int k0=i>j?max(a+1,b-gap):max(0,a-gap),k1=i>j?min(b-1,a+gap):min(N,b+gap);'
  add(a,a+'''
   // Move the first gap toward the boundary of the current block and
   // keep a singleton as the alternative, or leave the singleton first.
   if(t>=0&&(brace&48)){
    int dl=coalBwd[xi],dr=coalFwd[yj];
    auto shift=[&](int span){
     if(gap>2||span<=1)return gap;
     if(brace&16)return gap==1?span:1;
     return gap==1?1:span;
    };
    int left=shift(dl),right=shift(dr);
    k0=i>j?max(j+1,i-left):max(0,i-left);
    k1=i>j?min(i-1,j+right):min(N,j+right);
    TRACE
   }'''.replace('TRACE','++closes;changedGap+=(left!=gap||right!=gap);'if live else ''))
 if live:
  add('   int d=w.before(h);','''   if((brace&4096)&&!(++available&511)){
    if(L<0||L>=C||C>=D||D>N)abort();
    Move v=h;deltaBlock(s,v);
    if(v.dC!=h.dC||v.dGi!=h.dGi||v.dEi!=h.dEi)abort();
    ++checkGap;
   }
   int d=w.before(h);''')
  add(' if(kept<0)return false;\n k=kept;', ' if(kept<0)return false;\n k=kept;')
  add(' m.dC=(s.PO[k]-s.PO[i])*p-(s.PP[k]-s.PP[i])*q;',''' m.dC=(s.PO[k]-s.PO[i])*p-(s.PP[k]-s.PP[i])*q;
 if((brace&4096)&&!(++protectedLinks&255)){
  Move h=m;deltaBlock(s,h);
  if(m.dC!=h.dC||m.dGi!=h.dGi||m.dEi!=h.dEi)abort();
  ++checkGap;
 }''')
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 z=solver(dunlin())
 save('brace',safe(z))
 for m in (1,2,3,8,16,32,221):
  v=solver(dunlin(),m)
  print(m,len(v))
