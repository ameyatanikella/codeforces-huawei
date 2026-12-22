from build import *
s=(d/'crowd.cpp').read_text()
def zipper(s,mode):
 s=s.replace('unsigned hash;double value;', 'unsigned hash;double value,raw;ll load;')
 s=s.replace(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',''' struct Half{double raw;ll load;unsigned sig;short id,v;};
 Half half[M][1024];Back save[M][W];
 int dir;
 void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){''')
 s=s.replace('  int m=units;\n  Line*x=', '''  int m=units;
  unsigned all=0;
  auto edge=[&](int x,int y){return rev?w(y,x):w(x,y);};
  double goal=0;
  for(int i=0;i<m;i++)all^=key[i],goal+=prior[i]-po[i]*job[i].p*INV_B;
  goal+=prior[m]+1e-12;
  int cut=-1,left=0,right=0;
  Line*x=''')
 s=s.replace('unsigned h=t.hash^key[i];','unsigned h=t.hash^key[dir==2?m-1-i:i];')
 s=s.replace('    t.rem.del(i);t.due.del(z.deadline);','''    if(dir){
     t.raw+=edge(job[t.last].last,z.from)-t.load*z.p*INV_B;
     t.load+=z.o;
     if(dir==1){
      save[k][j]=route[k][j];
      half[k][c.code>>22]={t.raw,t.load,c.code,(short)j,(short)z.last};
     }else if(k<m-1){
      unsigned sig=all^c.code;auto&f=half[m-k-2][sig>>22];
      if(sig==f.sig){
       double q=t.raw+f.raw+edge(z.last,f.v)-f.load*t.load*INV_B;
       if(q>goal)goal=q,cut=k,left=f.id,right=j;
      }
     }
    }
    t.rem.del(i);t.due.del(z.deadline);''')
 s=s.replace('  if(best>=0){\n   int ids[M];', '''  if(cut>=0){
   int ids[M];
   for(int i=0;i<=cut;i++){auto z=route[cut-i][right];ids[cut-i]=z.job;right=z.father;}
   for(int i=m-cut-2;i>=0;i--){auto z=save[i][left];ids[m-1-i]=m-1-z.job;left=z.father;}
   auto p=s.p;int a=l;
   for(int k=0;k<m;k++){
    auto&z=job[ids[rev?m-1-k:k]];
    if(a+z.len>r)return;
    for(int j=z.at;j<z.to;j++)p[a++]=s.p[j];
   }
   if(validOrder(p)&&fullCost(p)<=B&&scoreF(p)>s.F()+1e-12){s.init(p);offerBest(s);return;}
  }
  if(best>=0){
   int ids[M];''')
 s=s.replace('   scan(s,rng,l,l+a,rng.range(2),stop);','''   bool rev=rng.range(2);double keep=s.F();
   dir=GATE;scan(s,rng,l,l+a,rev,stop);
   if(dir&&s.F()==keep&&elapsed()<stop){dir=2;scan(s,rng,l,l+a,!rev,stop);}'''.replace('GATE',mode))
 # Entries are valid for only one partition, ignore missing and stale halves.
 s=s.replace('  for(int k=0;k<m&&n;k++){','  if(dir==1)for(int k=0;k<m;k++)for(auto&h:half[k])h.id=-1;\n  for(int k=0;k<m&&n;k++){').replace('if(sig==f.sig)','if(f.id>=0&&sig==f.sig)')
 return s
v={'twinbeam':zipper(s,'1'),'duplexbeam':zipper(s,'rng.range(2)')}
compile_cases(v,sys.argv[1:])
