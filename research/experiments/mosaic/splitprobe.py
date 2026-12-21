from pathlib import Path
import sys
d=Path(__file__).parent
s=(d/'base.cpp').read_text()
s=s[:s.index(' vector<pair<string,vector<int>>>seeds;\n vector<int>edf=')]
s=s.replace('int main(){',(d/'split.inc').read_text()+'\nint main(int argc,char**argv){')
s+='''
 vector<int>p(N);auto f=fopen(argv[1],"r");
 for(auto&v:p){if(fscanf(f,"%d",&v)!=1)abort();v--;}
 if(!validOrder(p))abort();
 State s;s.init(p);offerBest(s);double f0=100*exp(BEST_F)/U;
 static Split c;
 double t=elapsed();c.solve(s,rng,t+TL);
 fprintf(stderr,"%.8f %.8f %.4f %d %d %d",f0,100*exp(BEST_F)/U-f0,elapsed()-t,0,0,0);
 for(int i=2;i<=9;i++)fprintf(stderr," %d",0);fprintf(stderr,"\\n");
 for(int v:BEST.p)printf("%d ",v+1);
}
'''
Path('bin/mosaic/splitprobe.cpp').write_text(s)
