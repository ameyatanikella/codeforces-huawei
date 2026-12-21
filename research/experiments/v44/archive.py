from profile import base,b
from branch import counts
from pathlib import Path
def instrument(t):
 s=counts(t)
 s=s.replace('int main(){','static vector<int>in44,post44;int main(){')
 s=s.replace('    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));','''    in44=cur.p;
    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));
    post44=cur.p;''')
 s=s.replace(' fputs(buf.c_str(),stdout);',''' fputs(buf.c_str(),stdout);
 if(net.n&&!in44.empty()&&getenv("SAVE44")){
  FILE*f=fopen(getenv("SAVE44"),"wb");if(!f)return 4;
  fwrite(&N,4,1,f);fwrite(&net.n,4,1,f);
  for(auto*q:{&in44,&post44,&BEST.p})fwrite(q->data(),4,N,f);
  for(int i=0;i<net.n;i++)fwrite(net.p[i],2,N,f);
  fclose(f);
 }''')
 return s
if __name__=='__main__':(b/'archive.cpp').write_text(instrument(base()))
