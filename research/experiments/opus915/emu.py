"""emu.py SRC OUT : judge-like clock. CPU time, but guide work costs GK and beam work BMK judge-seconds per Mac second (annealing 1:1)."""
from pathlib import Path
import sys
s=Path(sys.argv[1]).read_text()
i=s.index('#if defined(_WIN32) || defined(MOCK_WIN)')
s=s[:i]+'''static double SKEW=0,GKJ=getenv("GKJ")?atof(getenv("GKJ")):.30,BMK=getenv("BMK")?atof(getenv("BMK")):1.7;
static double rawT(){return (clock()-CPU_START)*1./CLOCKS_PER_SEC;}
static double elapsed(){return rawT()+SKEW;}
struct Skew{double t,k,s;Skew(double k):t(rawT()),k(k),s(SKEW){}~Skew(){double d=rawT()-t;SKEW=s+(k-1)*d+inner;inner=0;}static inline double inner=0;};
'''+s[s.index('struct RNG{'):]
def R(a,b):
    global s
    assert s.count(a)==1,(s.count(a),a);s=s.replace(a,b)
# guide: whole sweeps
R(' double sweep(int R,int steps,double tol,float damp){',' double sweep(int R,int steps,double tol,float damp){struct Z{double t=rawT();~Z(){SKEW+=(GKJ-1)*(rawT()-t);GT+=rawT()-t;}}z;')
R('struct Guide{','static double GT=0;\nstruct Guide{')
# beam: charge per layer, excluding guide time inside
R('  for(int k=0;k<N;k++){\n   for(int j:G.out[k])if(ag[G.slot[j]]==j)ag[G.slot[j]]=Guide::E;','  for(int k=0;k<N;k++){struct Z{double t=rawT(),g=GT;~Z(){SKEW+=(BMK-1)*(rawT()-t-(GT-g));}}z;\n   for(int j:G.out[k])if(ag[G.slot[j]]==j)ag[G.slot[j]]=Guide::E;')
s=s.replace('struct Skew{double t,k,s;Skew(double k):t(rawT()),k(k),s(SKEW){}~Skew(){double d=rawT()-t;SKEW=s+(k-1)*d+inner;inner=0;}static inline double inner=0;};\n','')
Path(sys.argv[2]).write_text(s)
