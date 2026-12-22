from pathlib import Path
import sys
s=Path(sys.argv[1]).read_text();n0=len(s)
def R(a,b,n=1):
    global s
    c=s.count(a);assert c==n,(c,a[:90]);s=s.replace(a,b)
# circuit.plan is the constant 8
R('insert(BADN&&!(plan&32)?BADA[r.range(BADN)]:r.range(N));','insert(BADN?BADA[r.range(BADN)]:r.range(N));')
R('int span=min(N,plan&1?8:plan&2?55:20);','int span=min(N,20);')
a=s.index('  if(plan&4){');b=s.index('  for(int t=0;n<span&&t<n;t++){',a);s=s[:a]+s[b:]
R('   if(plan&8){insert(v);insert(s.at(a-1));}','   insert(v);insert(s.at(a-1));')
R('int rounds=plan&16?256:plan&64?4096:1024;','int rounds=1024;')
R('double t=(plan&128?.95:plan&256?2.85:1.78)/invT;','double t=1.78/invT;')
R('if(!(plan&512))room+=relief.add(s,m);','room+=relief.add(s,m);')
R('-(plan&1024?.6:.28)*scal','-.28*scal')
R('  if(!(plan&2048)||!moved){s=keep;w=tab;}else chosen=moved;\n','  s=keep;w=tab;\n')
R('static constexpr int plan=8;int at[505]','int at[505]')
R('soft&&circuit.plan&&frac>(circuit.plan&4096?.58:.12)&&frac<.958&&!(iters&(circuit.plan&8192?4095:circuit.plan&16384?32767:16383))','soft&&frac>.12&&frac<.958&&!(iters&16383)')
R('soft&&dual.mode&&frac','soft&&frac')
R('||(!shift&&mode==2))continue','||0)continue');s=s.replace('>8||0)continue','>8)continue')
R('||(mode==3&&u!=f&&v!=t))continue','))continue') if '||(mode==3&&u!=f&&v!=t))continue' in s else None
s=s.replace('if((u==f&&v==t)))continue','if(u==f&&v==t)continue').replace('if((u==f&&v==t))continue','if(u==f&&v==t)continue')
R(' int mode=1,extent=12',' int extent=12')
# windows: one scan routine serves every move type
a=s.index(' using V=short __attribute__((__vector_size__(16)));');b=s.index(' void update(const State&s,const Move&m,int diff){',a)
c=s.index(' int charge(int a,int b,int e)const{')
s=s[:a]+''' template<class Reject>int delta(const State&s,const Move&m,int old,Reject)const{
  if(freeAll)return 0;
  const int a=m.a,b=m.b,c=m.c,j=m.j,d=c+1;int z;
  if(m.type==2){
   z=0;const int t[3][3]={{a,b,d-b},{j,d,a-j},{b,j,d-j-b+a}};
   for(auto&q:t){const int x=scan(q[0],q[1],q[2]);if(x==forbidden)return x;z+=x;}
   return z-old;
  }
  if(m.type){
   int x=s.p[a],y=s.p[c],u=distance(x,c),v=distance(y,a);
   if(max(u,v)>8)return forbidden;
   return weight[a]*u+weight[c]*v-D[a]-D[c];
  }
  if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)return forbidden;
  z=charge(a,b,d);
  return z==forbidden?z:z-old;
 }
'''+s[b:]
s=s[:c]+''' // Penalty of the slots [a,e) after a shift by sh.
 int scan(int a,int e,int sh)const{
  int z=0;for(int k=a;k<e;k++){const int d=max({0,LOK[k]-sh,HIK[k]+sh});if(d>8)return forbidden;z+=d*weight[k];}
  return z;
 }
'''+s[c:]
s=s.replace(',[](int){return false;})',',0)').replace(',no);',',0);').replace("  auto no=[](int){return false;};\n",'').replace(' auto no=[](int){return false;};\n','')
Path(sys.argv[2]).write_text(s);print(n0,len(s))
