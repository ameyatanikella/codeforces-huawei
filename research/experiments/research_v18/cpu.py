from pathlib import Path
import sys,subprocess
def build(s,name):
 k=s.index('#if defined(_WIN32)');j=s.index('struct RNG {',k)
 s=s[:k]+'''static double elapsed(){return double(clock()-CPU_START)/CLOCKS_PER_SEC;}
 '''+s[j:]
 Path(name+'.cpp').write_text(s)
 subprocess.run(['clang++','-std=c++20','-O3',name+'.cpp','-o',name],check=True)
if __name__=='__main__':build(Path(sys.argv[1]).read_text(),sys.argv[2])
