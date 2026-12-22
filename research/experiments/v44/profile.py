from pathlib import Path
from hashlib import sha256
b=Path('bin/v44_study')
def base():
    s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
    assert sha256(s.encode()).hexdigest()=='30079fa28fd5a097f52b5d568264dc2f1328be4afb95aa302052d83a534f0079'
    return s
def profile(s):
    def sub(x,y):
        nonlocal s
        assert s.count(x)==1,x
        s=s.replace(x,y)
    sub('static bool chainStep(','''static long long chains44,starts44,closed44,rev44,dups44,obs44;
static unsigned long long seen44[1<<17],last44;
static int long44[10],change44[10];
static bool chainStep(''')
    sub(' oldKey[depth]={',' ++chains44;starts44+=depth==prevDepth;\n oldKey[depth]={')
    sub('   // The widening gate','''   // The widening gate''')
    sub('     prevDepth=fraction>=origin?layers:0;', '''     prevDepth=fraction>=origin?layers:0;
     unsigned long long sig=(s.p[m.a]*503ull+s.p[m.b])*503+s.p[m.c];
     sig=sig*503+1+s.at(m.a-1);sig=sig*503+1+s.at(m.b-1);sig=sig*503+1+s.at(m.c+1);
     sig=sig*503+(m.b-m.a);sig=sig*503+(m.c-m.b+1);
     int ix=(sig*11400714819323198485ull)>>47;
     dups44+=(seen44[ix]==sig);seen44[ix]=sig;++obs44;''')
    sub('      ++accepted;if(!win.total)offerBest(s);','      ++closed44;++accepted;if(!win.total)offerBest(s);')
    sub(' double nextMerge=.625;',''' double nextMerge=.625;
 int count44=0,prev44[505],prev2[505];
 double best44=0;
 for(int a=0;a<N;a++)prev44[a]=prev2[a]=s.at(s.pos[a]+1);''')
    sub('   if(soft&&dual.mode', '''   if(frac>=count44*.05){
    double F=100*exp(BEST_F)/U;
    double G=100*exp(s.F())/U;
    int k=0,j=0,a1=0,a2=0,a3=0,edges=0;
    for(int v=0;v<N;v++){
     int b=s.at(s.pos[v]+1); k+=prev44[v]!=b;j+=prev2[v]!=b;
     prev2[v]=prev44[v];prev44[v]=b;
     if(b>=0){
      int e=0;for(int i=0;i<PREFN[v];++i)e|=preferred[v][i]==b;
      a1+=e;edges++;
      a2+=hi[v]==s.pos[v]||lo[v]==s.pos[v];
      a3+=trust[v]>=15;
     }
    }
    fprintf(stderr,"snap %d %ld %ld %lld %lld %lld %lld %lld %.8f %.8f %.8f %.6f %.6f %.6f %.3f %d %d %d %d %d %d %.6f %.6f %.6f %.6f\\n",count44++,iters,accepted,chains44,starts44,closed44,dups44,obs44,F,G,F-best44,pressure/scale,1/invT/scale,price,control,win.total,k,j,a1,a2,a3,s.cost*INV_B,s.E,s.G,elapsed());
    best44=F;
    fprintf(stderr,"order");for(int v:s.p)fprintf(stderr," %d",v+1);fputc(10,stderr);
   }
   if(soft&&dual.mode''')
    sub(' closeWindows();\n offerBest(s);', ''' closeWindows();
 fprintf(stderr,"stats %lld %ld %ld\\n",chains44,iters,accepted);
 offerBest(s);''')
    sub(' const vector<int>&out=', ''' fprintf(stderr,"end %.9f %.9f\\n",100*exp(BEST_F)/U,elapsed());
 const vector<int>&out=''')
    return s
if __name__=='__main__':(b/'trace.cpp').write_text(profile(base()))
