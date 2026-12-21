from pathlib import Path
p=Path('candidate.cpp').read_text().split('int main(){')[-1]
Path('upper.cpp').write_text('#define main solver_main\n#include "candidate.cpp"\n#undef main\n'+Path('upper.inc').read_text()+'\nint main(int argc,char**argv){'+p.split(' double maxRowS=0;')[0]+''' if(argc!=2)return 1;
 printf("%.12f\\n",bound(atof(argv[1])));
}
''')
