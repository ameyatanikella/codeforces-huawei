from pathlib import Path
import sys
here=Path(__file__).resolve().parent
root=here.parents[2]
base=(root/'research/sources/former_names/solver_v38_original.cpp').read_text()
def change(s,a,b):
    assert s.count(a)==1,a
    return s.replace(a,b)
def transform(s,conf=None):
    decl=[]
    def knob(name,val,type='int'):
        var='p_'+name
        if conf is None:decl.append('static const '+type+' '+var+'='+('atoi' if type=='int' else 'atof')+'(envs("F_'+name+'","'+str(val)+'"));')
        else:decl.append('static constexpr '+type+' '+var+'='+str(conf.get(name,val))+';')
    for k,v in [('TTL',4),('REP',0),('WEAK',0.),('POP',0.),('GATE',1.),('EARLY',.3),('GAPS',0),('SKIP',0),('CLOSE',0),('LEVEL',7)]:
        knob(k,v,'int' if type(v)==int else 'double')
    s=change(s,'static int layers;','\n'.join(decl)+'''
static int layers;
static long starts42,trials42,skips42,steps42,win42;
struct Memo42{unsigned sig;int date;float cost;};
static Memo42 cache42[1<<16];
static unsigned salt42;
''')
    s=change(s,'int old=w.before(m);','++steps42;int old=w.before(m);')
    s=change(s,'if(z<low)g=k,low=z;', '''z-=p_WEAK*(res[x]+bid[y]);
  if(z<low)g=k,low=z;''')
    s=change(s,'layers=7;', 'layers=p_LEVEL;')
    s=change(s,'int trials=span?nextK:0;','''int trials=span?nextK:0;
  int moreTrials=0;
  unsigned from=salt42;''')
    s=change(s,'if(i==j||i==j+1)continue;', '''if(i==j||i==j+1){
    if(p_SKIP&&moreTrials++<p_SKIP)trials+=2;
    continue;
   }
   if(p_GAPS&&len>=2&&gap>1){
    from^=from<<13;from^=from>>17;from^=from<<5;
    gap=2+((uint64_t(from)*p_GAPS)>>32);
   }''')
    s=change(s,'if(k==a||k==b)continue;', 'if(k==a||k==b||(p_SKIP&&side&&k0==k1))continue;')
    s=change(s,'int hist[505];','int hist[505];double freq42[505];fill_n(freq42,N,.25);')
    s=change(s,'double goal=N*(1-exp(-kept*target*8192/N));','''double pop=N;
    if(p_POP){
     double a=0,b=0;
     for(int k=0;k<N;k++){
      int v=s.p[k];
      double &f=freq42[v];f+=.04*((s.at(k+1)!=old42[v])-f);
      a+=f;b+=f*f;
     }
     pop-=p_POP*(N-clamp(a*a/(b+1e-12),.25*N,double(N)));
    }
    double goal=pop*(1-exp(-kept*target*8192/pop));''')
    s=change(s,'int changes=0;','int changes=0;int old42[505];if(p_POP)copy_n(hist,N,old42);')
    s=change(s,'if(d+grant>bump&&precedenceBlock(s,m)){','''if(d+grant*p_GATE>bump&&precedenceBlock(s,m)){
     ++trials42;
     Memo42 *mark=nullptr;
     salt42=(unsigned)(rng.s>>22);
     if(p_TTL&&fraction>=p_EARLY){
      // Remember the three broken directed links. Absolute positions can drift.
      unsigned code=unsigned(s.p[m.a])*259471u+s.p[m.b]*509u+s.p[m.c];
      code^=unsigned(s.p[m.b-1]*509+s.at(m.c+1)+2)*0x8538eca9u;
      code^=unsigned(s.at(m.a-1)+2)*0x993ac2f7u;
      mark=cache42+((code*0x9e3779b9u)>>16);
      if(code==mark->sig&&tick-mark->date<p_TTL&&(!p_REP||d+coin<=mark->cost)){
       ++skips42;return;
      }
      *mark={code,tick,float(d+coin)};
     }
     ++starts42;''')
    s=change(s,'if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','''if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){
      if(mark&&p_CLOSE==0)mark->date=-100000;
      ++win42;''')
    s=change(s,'closeWindows();\n offerBest(s);','''closeWindows();
 fprintf(stderr,"stats %ld %ld %ld // it %ld tries %ld skip %ld\\n",starts42,steps42,win42,iters,trials42,skips42);
 offerBest(s);''')
    return s
if __name__=='__main__':
    (root/'bin/v42_study/front.cpp').write_text(transform(base))
