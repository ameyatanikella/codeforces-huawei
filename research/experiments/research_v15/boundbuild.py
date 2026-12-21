from pathlib import Path
s=Path('solver_v14.cpp').read_text()
s=s[:s.index('// ---- seeds',s.index('int main()'))].replace('int main()','int main(int argc,char **argv)')+Path('coupled.inc').read_text()
Path('coupled.cpp').write_text(s)
