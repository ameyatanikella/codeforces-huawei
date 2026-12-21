from pathlib import Path
p=Path('verify.cpp')
s=p.read_text().replace('   State tracked=a;',Path('hole_test.inc').read_text()+'   State tracked=a;')
s=s.replace(' int repairs=0',' int nHole=0,noHole=0,longH=0;\n int repairs=0').replace(' printf("geometry',' printf("hole accept %d reject %d long %d\\n",nHole,noHole,longH);assert(nHole&&noHole&&longH);\n printf("geometry')
p.write_text(s)
