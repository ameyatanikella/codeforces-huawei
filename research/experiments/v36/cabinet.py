exec(open("counter.py").read())
add('int main(){','static vector<int> stage0;static uint64_t r0;')
add('    static Band w;double now=BEST_F;', '    stage0=cur.p;r0=rng.s;')
rep(' fputs(buf.c_str(),stdout);',r''' fputs(buf.c_str(),stdout);
 if(const char*name=getenv("CABINET")){
  auto write=[&](const char*ext){auto f=fopen((string(name)+ext).c_str(),"wb");if(!f)abort();return f;};
  FILE*f=write(".start");
  for(int v:stage0.empty()?out:stage0)fprintf(f,"%d ",v+1);
  fclose(f);
  if(!stage0.empty()&&net.n){
   f=write(".bin");
   auto push=[&](const void*a,size_t b){if(fwrite(a,1,b,f)!=b)abort();};
   push(&net.n,4);push(net.p,net.n*sizeof(net.p[0]));
   push(&r0,sizeof r0);push(&memory0,sizeof memory0);push(res,sizeof res);push(bid,sizeof bid);
   push(shock,sizeof shock);
   for(int a=0;a<N;a++){
    push(&PREFN[a],4);if(PREFN[a])push(preferred[a].data(),sizeof(int)*PREFN[a]);
   }
   fclose(f);
  }
 }''')
