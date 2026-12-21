// A step through the orientation / displacement requests for this pair.
struct Tour {
 unsigned char visits[1<<15]={},local[512]={},pattern[256];
 int chance=atoi(envs("GAPF","11")),which=atoi(envs("GAPW","0")),action=atoi(envs("LIST","1"));
 int base=atoi(envs("INC","11"));
 int choice(int u,int v,int dir,bool&side,int gap,uint64_t r){
  if(int(r>>28&15)>=chance)return gap;
  unsigned key=(unsigned(u*505+v)*2654435769u)>>17;
  unsigned pull=visits[key]++;
  unsigned n=(key+(pull*base))&63;
  if(!which){
   side=dir&&(n&3)?dir==2:bool((n>>2)&1);
   return n>=40?1+((n-40)>>2):side?coalFwd[v]:coalBwd[u];
  }
  if(which==1){
   side=bool((n&1)^bool(dir>>1));
   return 1+((n>>1)%6);
  }
  if(which==2){
   side=dir&&(n&3)?dir==2:bool((n>>2)&1);
   return n<24?1+(n>>3):gap;
  }
  if(which==3)return n<32?1+((n>>2)%5):gap;
  return gap;
 }
 int lottery(int u,uint64_t r){
  if(!action||(action==2&&(r&64)))return r>>35&31;
  return (u*427+local[u]++*base)&31;
 }
} tour;
