from pathlib import Path
from shrink import compact
import re,sys
exec(Path('r10.py').read_text().split("\nPath('lab.cpp')")[0])
# Use the archived successful solver. Drop the previous interval crossover and
# recursive reconnection pass to leave space for two new dynamic programs.
replace_section('static bool reconnect(','struct ExchScratch')
replace_section('static void commonInterval','static void exactBudget')
rep('  vector<int>alternate;','')
rep('  if(m.type==2)++n4;','')
rep(' long n4=0;','')
rep(' if(getenv("LOG"))fprintf(stderr," it%ld a%ld n4%ld adj%.3f ",iters,accepted,n4,adj);','')
replace_section('   if(mainPass){\n    if(sched==1)','   if(N>=20&&(iters&16383)',"")
replace_section(' const int local=atoi',' const bool adapt=', ''' const int local=2;
 if(heat>.5&&N>=50)edgePrices(1.0/max(1.0,Qsum+s.G));
 const double cooldown=1,stopsoft=.96,CH=.15;
 const int mode=2,width=4,bias=6;
 const double factor=1,initprice=.45;
''')
rep('    if(mainPass&&iters&&(iters&2097151)==0&&burst)edgePrices(s.invQG);','')
replace_section(' const int fq=atoi',' if(shortlist)initQ',' const int fq=11;extended=1;\n')
replace_section(' alpha=atof',' for(int u=0;u<N;++u)for(int v=0;v<N;++v)',' alpha=.72;beta=.55;gammaX=.48;depth=4;\n')
s=re.sub(r'\bbeta\b','mixPrice',s)
stit=Path('stitch.inc').read_text().split('static void stitchSearch')[0].replace('atoi(envs("SPAN","500"))','N').replace('{fprintf(stderr,"INVALID");return false;}','return false;')
insert('int main(){',stit)
replace_section('   double cut=atof',' const vector<int>&out=BEST', '''   anneal(cur,rng,TL*.910,.7);
   if(N>=50&&!BEST.p.empty()){
    State z=BEST;
    for(int i=0;i<2*min(96,records)&&elapsed()<TL*.955;++i)
     twin(z,bank[(records-1-i/2)%96],i&1,TL*.955,72,1);
   }
   if(!BEST.p.empty()){
    cur=BEST;
    if(N>=30&&elapsed()<TL*.964){
     int n=N+1;
     vector<double>e(n*n);
     for(int i=0;i<N;++i)for(int j=0;j<N;++j)e[i*n+j]=sv(i,j)*cur.invQG-.002*rv(i,j);
     for(int k=0;k<4&&elapsed()<TL*.966;k++)if(!stitch(cur,TL*.966,k?3:7,1.0,e))break;
    }
    cur=BEST;
    exchangeSearch(cur,rng,TL*.977,lagMu);
    cur=BEST;
    for(int it=0;elapsed()<TL*.994;it++){
     double cw=(lagMu>0&&(it&1))?1+lagMu:1;
     int op=it%5;
     if(op==0)frontierSearch(cur,rng,7,1+rng.range(5),cw,TL*.994);
     else if(op==1)mergeChains(cur,rng,0,N,cw);
     else if(op==2)assignFragments(cur,rng,1+rng.range(4),cw);
     else if(op==3)reinsertK(cur,rng,N<=250?6:5,cw,TL*.994);
     else {
      int m=min(N,8+rng.range(11)),n=min(N,m*(1+rng.range(5)));
      int l=rng.range(N-n+1);
      diagram(cur,rng,l,l+n,m,64,TL*.994,cw);
     }
    }
    cur=BEST;
    polish(cur,TL);
   }
  }
 }
''')
# Safety on the two clocks even if CPU time under-reports. Do not spend 5.8 wall seconds.
rep('wall*(4.75/5.8)','wall*(4.75/4.92)')
rep('static double res[505]', 'static double res[505]')
# No submission-specific settings beyond timer and RNG.
if 'screen' in sys.argv:
 s=s.replace(' const int local=2;', ' const int local=atoi(envs("LOCAL","2"));')
 s=s.replace('TL*.910,.7','TL*atof(envs("CUT",".910")),.7')
 s=s.replace('stopsoft=.96,CH=.15','stopsoft=atof(envs("SOFT",".96")),CH=atof(envs("CH",".15"))')
 s=s.replace('const double factor=1,initprice=.45;','const double factor=atof(envs("FACT","1")),initprice=atof(envs("EXTRA",".45"));')
 s=s.replace('   if(N>=20&&(iters&16383)', '   if(mainPass)frac=frac*(1+atof(envs("SCHED","0"))*(frac-1));\n   if(N>=20&&(iters&16383)')
 s=s.replace('TL*.955,72,1','TL*.955,atoi(envs("BAND","72")),1')
 s=s.replace('const int mode=2,width=4,bias=6;', 'const int mode=atoi(envs("MODE","2")),width=4,bias=6;')
 s=s.replace('const int fq=11;', 'const int fq=atoi(envs("FQ","11"));')
 Path("lab.cpp").write_text(s)
else:
 Path('candidate.cpp').write_text(s)
 c=compact(s)
 Path('compact.cpp').write_text(c)
 print(len(c),c.count('\n'),len(c)+c.count('\n'))
