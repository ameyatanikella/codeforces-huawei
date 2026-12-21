exec(open("mentor.py").read())
add('struct Band{',inc('fragility'))
rep(' void mentor(const State&s,RNG&rng){',' void mentor(const State&s,RNG&rng){')
cut('  load(s);int steps=atoi', ' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',r'''  load(s);
  fault.prepare(s);for(int i=1;i<N;i++)fault.build(s,i);
  FILE*f=fopen(getenv("EMIT"),"wb");if(!f)abort();
  for(auto&e:ref){
   float a[]={float(e.gain),float(e.occurrences),float(e.l),float(e.r),float(N)};
   fwrite(a,4,5,f);
   for(int k=1;k<N;k++){
    float flag=binary_search(e.need.begin(),e.need.end(),k);
    fwrite(&flag,4,1,f);fwrite(fault.arr[k].data(),4,fault.F,f);
   }
  }
  fclose(f);
 }
''')
rep('int main(int argc,char**argv){','#define main epoch_main\n#include "epochread.cpp"\n#undef main\nint main(int argc,char**argv){')
add(' if(argc>1){\n  FILE*f=fopen(argv[1],"r");',r''' if(argc==3){
  FILE*f=fopen(getenv("EMIT"),"wb");if(!f)abort();
  for(int side=0;side<2;side++){
   auto a=readOutput(argv[1+side],N),b=readOutput(argv[2-side],N);
   auto t=get(argv[1+side],N);if(t.size()<60)continue;
   int common=0;for(int i=0;i<N;i++)common+=a.next[i]==b.next[i];
   if(common>=.985*N)continue;
   State s;s.init(vector<int>(a.id,a.id+N));edgePrices(s.invQG);
   net.n=0;
   for(auto&x:t)if(x.fraction>=.28&&net.n<net.M-1)copy_n(x.id,N,net.p[net.n++]);
   memory0.seen=0;fill_n(memory0.n,N,0);
   for(int j=1;j<=7;j++){State u;Record &v=t[(t.size()*j)/8];u.p.assign(v.id,v.id+N);memory0.update(u);}
   fault.prepare(s);
   float info[]={1,0,0,float(N),float(N)};
   fwrite(info,4,5,f);
   for(int k=1;k<N;k++){
    fault.build(s,k);int v=s.p[k-1];
    float flag=a.next[v]!=b.next[v];fwrite(&flag,4,1,f);fwrite(fault.arr[k].data(),4,fault.F,f);
   }
  }
  fclose(f);return 0;
 }''')
