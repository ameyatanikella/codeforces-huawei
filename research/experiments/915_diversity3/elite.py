from build import *
s=(d/'crowd.cpp').read_text()
policy='slot=same*10>=N*9?close:worst;if(qualityNow<quality[slot])return;'
def adapt(s):
 return s.replace(policy,'''int second=0;
   for(int i=0;i<16;i++)if(i!=close)second=max(second,hit[i]);
   slot=2*same>=N+second-1?close:worst;
   if(qualityNow<quality[slot])return;''')
def packed(s):
 s=s.replace(' double quality[16]{};',' double quality[16]{};short overlap[16][16]{};')
 s=s.replace(' void save(const State&s,double qualityNow){',''' void save(const State&s,double qualityNow){
  if(count<16)for(int i=0;i<count;i++){
   int n=0;for(int k=0;k<N-1;k++)n+=next[s.p[k]][i]==s.p[k+1];
   overlap[slot][i]=overlap[i][slot]=n;
  }''')
 return s.replace(policy,'''int sim=same;
   slot=qualityNow>=quality[close]?close:-1;
   for(int i=0;i<16;i++)for(int j=0;j<i;j++)if(overlap[i][j]>sim){
    sim=overlap[i][j];slot=quality[i]>quality[j]?j:i;
   }
   if(qualityNow>=quality[worst]&&same*10<9*N)slot=worst;
   if(slot<0||qualityNow+.0007<quality[slot])return;
   for(int i=0;i<16;i++)overlap[slot][i]=overlap[i][slot]=hit[i];''')
def replace(s):
 return s.replace(policy,'''slot=-1;
   for(int i=0;i<16;i++)if(quality[i]<qualityNow&&(slot<0||hit[i]>hit[slot]))slot=i;
   if(slot<0)return;''')
def relative(s):
 return s.replace(policy,'''double best=-1e9;
   for(int i=0;i<16;i++){
    double z=qualityNow-quality[i]+.000014*hit[i];
    if(z>best)best=z,slot=i;
   }
   if(qualityNow<quality[slot])return;''')
v={'twinslot':adapt(s),'packset':packed(s),'nearest':replace(s),'relative':relative(s),'exact':s.replace('s.F()-pressure*win.total;\n     if(f>high)','s.F();\n     if(f>high)')}
compile_cases(v,sys.argv[1:])
