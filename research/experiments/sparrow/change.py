from pathlib import Path
import sys,re,subprocess,difflib
b=Path('bin/sparrow')
def pp(p):
 s=subprocess.check_output(['g++-16','-std=c++23','-E','-P',str(p)]).decode()
 s=s[s.find('struct RNG{'):] if 'struct RNG{' in s else s[s.rfind('struct RNG'):]
 return ''.join(s.split()).replace('{','{\n').replace('}','}\n').replace(';',';\n').splitlines()
if __name__=='__main__':
 a,c=map(pp,sys.argv[1:3])
 print(len(a),len(c),a[0][:60],c[0][:60])
 for t in difflib.SequenceMatcher(None,a,c,autojunk=False).get_opcodes():
  op,i,u,j,v=t
  if op!='equal':print('%s line %d-%d vs %d-%d'%(op,i,u,j,v),''.join(a[i:u])[:70],'>',''.join(c[j:v])[:94])
