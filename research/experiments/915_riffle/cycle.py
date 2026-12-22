from build import *
s=(d/'crowd.cpp').read_text()
def cycles(rule):
 return s.replace(' int at=2048,full[32768];',''' int at=200000,full[65536];
 uint32_t signature[65536];unsigned short duration[65536];int tenure=32;''').replace('  return t>>49;', '  return t>>32;').replace('  return at-full[index(s.cost+m.dC,s.Gi+m.dGi,s.Ei+m.dEi)]<=32;', '''  unsigned h=index(s.cost+m.dC,s.Gi+m.dGi,s.Ei+m.dEi),k=h>>16;
  return signature[k]==h&&at-full[k]<=duration[k];''').replace('  full[index(s.cost,s.Gi,s.Ei)]=++at;', '''  unsigned h=index(s.cost,s.Gi,s.Ei),k=h>>16;
  int delay=signature[k]==h?at-full[k]:200000;
  RULE
  signature[k]=h;full[k]=++at;'''.replace('RULE',rule))
v={'reactive':cycles('if(delay<300)tenure=min(768,tenure+12);else if(tenure>32)tenure--;duration[k]=tenure;'),
   'echoes':cycles('duration[k]=delay<1024?min(1024,2*delay+32):32;'),
   'revisit':cycles('duration[k]=delay<2048?min(1024,2*int(duration[k])+32):96;')}
compile_cases(v,sys.argv[1:])
