"""Use persistent interior links to choose whole runs at all depths."""
from front import base,root,change

def transform(src,conf=None):
    s=src
    settings=dict(tip=6,minimum=16,chain=0,bonus=0.,pull=0,slide=0,freeze=0,back=0,pace=1.,damp=0.)
    decl=[]
    for k,v in settings.items():
        t,f=('int','atoi') if type(v)==int else ('double','atof')
        if conf is None:decl.append(f'static const {t} c_{k}={f}(envs("R_{k.upper()}","{v}"));')
        else:decl.append(f'static constexpr {t} c_{k}={conf.get(k,v)};')
    s=change(s,'static int rare,activeP;', '\n'.join(decl)+'''
static int last42[505],first42[505],run42[505],back42[505],closed42[505];
static long count42,ok42;
static int rare,activeP;''')
    s=change(s,' int qidx=((N-1)*58)/100;', ''' // Only the sampler sees the contraction. The route still has N agents.
 int first=0;
 for(int j=0;j<N;j++){
  int u=s.p[j];closed42[u]=trust[u]>=c_minimum;
  if(!closed42[u]||j-first>=15){
   for(int k=first;k<=j;k++){
    int x=s.p[k];
    first42[x]=s.p[first];last42[x]=u;
    run42[x]=j-k+1;back42[x]=k-first+1;
   }
   first=j+1;
  }
 }
 int qidx=((N-1)*58)/100;''')
    for v,needle in [('r',' int x=s.pos[u],e=tableQ'),('a',' int i=s.pos[u]+1,e=tableQ')]:
        s=change(s,needle,f' if(int({v}>>32&7)<c_tip)u=last42[u];\n'+needle)
    for v,needle in [('r',' int y=s.pos[v];\n if(y==x||y==x+1)'),('a',' int j=s.pos[v];if(i==j||i-1==j)')]:
        s=change(s,needle,f' if(int({v}>>60&7)<c_pull)v=first42[v];\n'+needle)
    s=change(s,' if(int((r>>43)&7)<coalP)gap=side?coalFwd[v]:coalBwd[u];',''' if(int((r>>43)&7)<coalP)gap=side?coalFwd[v]:coalBwd[u];
 if(int((r>>50)&7)<c_slide)gap=side?run42[v]:back42[u];''')
    s=change(s,' int mn=i<j?(side?j+1:0):j+1,',''' if(int((a>>50)&7)<c_slide)gap=side?run42[v]:back42[u];
 int mn=i<j?(side?j+1:0):j+1,''')
    s=change(s,'   for(int side=0;side<2;side++){\n    int k=side?k1:k0;', '''   if(c_chain&&(c_chain==1||gap==c_chain-1)){
    int x=back42[xi],y=run42[yj];
    k0=i>j?max(a+1,b-x):max(0,a-x);
    k1=i>j?min(b-1,a+y):min(N,b+y);
   }
   for(int side=0;side<2;side++){
    int k=side?k1:k0;''')
    s=change(s,'int k=count++;\n  while(k&&key[k-1]<value)', '''if(p>=0&&closed42[p])value-=c_bonus;
  int k=count++;
  while(k&&key[k-1]<value)''')
    s=change(s,'double goal=N*(1-exp(-kept*target*8192/N));','''double pop=N-c_damp*(N-na);
    double goal=pop*(1-exp(-kept*target*8192/pop));''')
    s=change(s,'double target=factor*','double target=c_pace*factor*')
    s=change(s,'int old=w.before(m);','++count42;int old=w.before(m);')
    s=change(s,'if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){\n      ++ok42;')
    s=change(s,'closeWindows();\n offerBest(s);','''closeWindows();
 fprintf(stderr,"stats %ld %ld %ld\\n",count42,iters,ok42);
 offerBest(s);''')
    return s
if __name__=='__main__':
    (root/'bin/v42_study/contract.cpp').write_text(transform(base))
