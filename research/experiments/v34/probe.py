from pathlib import Path
import subprocess as sp,os,sys
s=Path('base.cpp').read_text()
inc=Path(sys.argv[1]+'.inc').read_text()
t=s[:s.index('int main(')]+inc+'''
int main(int argc,char**argv){
 T_START=chrono::steady_clock::now();
''' +s[s.index(' readAll();\n N=(int)readInt();'):s.index(' double maxRowS=0;')]+'''
 FILE*f=fopen(argv[1],"r");vector<int>p(N);
 for(int& i:p){if(fscanf(f,"%d",&i)!=1)return 1;--i;}
 if(!validOrder(p)||fullCost(p)>B)return 2;
 State a;a.init(p);offerBest(a);
 double old=100*exp(a.F())/U,st=elapsed();
 double end=st+atof(argv[2]);maxLen=atoi(argv[3]);keepA=atoi(argv[4]);kDepth=atoi(argv[5]);wiggle=atoi(argv[6]);cutOff=atof(argv[7]);
 while(elapsed()<end&&exchange(a,end)){}
 double t=elapsed()-st;
 if(!validOrder(a.p)||fullCost(a.p)>B)return 3;
 printf("%.12f %.12f %.6f %lld %lld %lld %lld",old,100*exp(a.F())/U,t,searched,checked,reconstructed,improved);
 for(int k=0;k<16;k++)printf(" %d",histLoop[k]);
 printf("\\n");
 FILE*out=fopen(argv[8],"w");for(int u:a.p)fprintf(out,"%d ",u+1);fclose(out);
}
'''
Path('probe.cpp').write_text(t)
sp.run(['g++','-std=c++20','-O3','-march=native','probe.cpp','-o',Path(os.environ['BINDIR'])/sys.argv[1]],check=True)
