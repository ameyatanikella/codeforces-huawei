"""Orthogonal, randomized block-boundary experiments on generated inputs.
Each assignment and its complement are measured on exactly the same case."""
from brace import *
flags='survival weakAnchors fanGaps chainGaps fanSpeed alwaysCoal longer lateFirst'.split()
def make():
 z=solver(dunlin())
 a='brace=atoi(envs("MODE","0"));'
 p='''brace=atoi(envs("MODE","0"));
 if(brace>=8192){
  int row=brace&31;
  RNG gen{0x9dda4123dc217525ULL^(B+rng.s)};
  int key[8];iota(key,key+8,0);
  for(int j=8;j>1;j--)swap(key[j-1],key[gen.qPlaceholder(j)]);
  unsigned signs=gen.next()>>56;
  for(int k=0;k<8;k++)if((row&1)^__builtin_parity((row>>1)&key[k]))signs^=1u<<k;
  int model=gen.qPlaceholder(3)+1,gap=gen.qPlaceholder(2)?16:32;
  int bits[8]={model,4,8,gap,64,128,256,1024};brace=0;
  if(row!=16)for(int k=0;k<8;k++)if(signs>>k&1)brace|=bits[k];
  fprintf(stderr,"mask %d %u %d %d %d\\n",row,signs,model,gap,brace);
 }
'''.replace('qPlaceholder','range')
 assert z.count(a)==1;z=z.replace(a,p)
 return z
def switch(z):
 # Try one step beyond a promising continuation only on the later stage.
 # This flag is orthogonal to the blocking and proposal changes.
 a='   layers=frac<.44?12:12;'
 assert z.count(a)==1
 return z.replace(a,'''   if(brace&1024){
    limitR=frac<.65?.205:.34;
    layers=frac<.65?8:12;
   }else layers=12;''')
def fixed(m):
 z=solver(dunlin(),m)
 return switch(z)if m&1024 else z
if __name__=='__main__':save('suture',safe(switch(make())))
