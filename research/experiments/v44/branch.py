"""Repeated cut proposals use disjoint screens from a longer candidate sequence."""
from profile import b,base
def counts(s):
    s=s.replace('static bool chainStep(', 'static long long n44=0,r44=0,c44=0,x44=0;\nstatic bool chainStep(')
    s=s.replace(' oldKey[depth]={',' ++n44;\n oldKey[depth]={')
    s=s.replace('     if(chainStep(s,win,m,d+coin,','     ++r44;if(chainStep(s,win,m,d+coin,')
    s=s.replace('      ++accepted;if(!win.total)offerBest(s);','      ++c44;++accepted;if(!win.total)offerBest(s);')
    s=s.replace(' closeWindows();\n offerBest(s);',''' closeWindows();
 fprintf(stderr,"stats %lld %ld %ld\\n",n44,iters,accepted);
 fprintf(stderr,"roots %lld %lld %lld\\n",r44,c44,x44);
 offerBest(s);''')
    return s

def change(s,config=None):
    if config is None:config={}
    def sub(x,y):
        nonlocal s
        assert s.count(x)==1,x
        s=s.replace(x,y)
    def val(k,v):
        return str(config.get(k,v)) if config else 'atoi(envs("R_'+k.upper()+'","'+str(v)+'"))'
    sub('static int nextK,stepK;', '''static int nextK,stepK;
// A retry varies the depths of the incoming or outgoing lists and
// the third cut. The cache cannot rule out any legal route.
static unsigned stamp44[65536],ticket44;
static const int mask44='''+val('mask',15)+', keep44='+val('keep',3)+', gap44='+val('gap',2)+', span44='+val('span',4)+', mix44='+val('mix',0)+', len44='+val('len',0)+''';''')
    sub('     prevDepth=fraction>=origin?layers:0;','''     prevDepth=fraction>=origin?layers:0;
     ticket44=0;
     if(prevDepth){
      unsigned h=((s.p[m.a]*503u+s.p[m.b])*503+s.p[m.c])*503u+s.at(m.a-1)+1;
      h=(h*503u+s.at(m.b-1)+1)*503u+s.at(m.c+1)+1;
      h=(h*503u+(m.b-m.a))*503u+(m.c+1-m.b);
      h*=2654435761u;
      auto &last=stamp44[h>>16];
      unsigned sig=(h<<16)|1u;
      unsigned curr=last;
      bool hit=(curr>>16)==(sig>>16)&&curr;
      last=hit?curr+2:sig;
      if((hit||mix44)&&int((rng.s>>25)&15)<=mask44)ticket44=(unsigned(rng.s>>17)|1u);
     }''')
    sub('  int z0=0,len=1;', '''  unsigned sel=ticket44;
  ticket44=(sel>>5)|(sel<<27);
  int z0=0,len=1;
  if(sel){
   limit=min(PREFN[u],stepK+int((sel>>4)%span44));
   n=min(nr[v],stepK+int((sel>>4)%span44));
   span=limit+n;
  }''')
    sub('   int gap=len;','''   int gap=len;
   if(sel&&t>=keep44*2){
    if(len44>0&&((sel>>(9+t/2))&1))gap=i==g?coalFwd[s.p[j]]:coalBwd[s.p[i-1]];
    else if((sel>>(11+t/2))&1)gap+=int((sel>>3)%gap44)+1;
   }''')
    if not config:sub('  if(sel){','  if(sel){++x44;')
    return s

if __name__=='__main__':
    (b/'counter.cpp').write_text(counts(base()))
    (b/'branch.cpp').write_text(change(counts(base())))
