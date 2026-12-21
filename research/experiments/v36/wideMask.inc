 static constexpr int words=WORDS0,M=64*words,H=1<<16,W=512,K=24;
 struct Mask{
  U64 a[words];
  Mask operator&(const Mask& x)const{
   Mask v;for(int i=0;i<words;i++)v.a[i]=a[i]&x.a[i];return v;
  }
  Mask operator|(const Mask& x)const{
   Mask v;for(int i=0;i<words;i++)v.a[i]=a[i]|x.a[i];return v;
  }
  Mask without(const Mask& x)const{
   Mask v;for(int i=0;i<words;i++)v.a[i]=a[i]&~x.a[i];return v;
  }
  Mask next()const{
   Mask v;for(int i=0;i<words;i++)v.a[i]=(a[i]<<1)|(i?a[i-1]>>63:0);return v;
  }
  Mask prev()const{
   Mask v;for(int i=0;i<words;i++)v.a[i]=(a[i]>>1)|(i+1<words?a[i+1]<<63:0);return v;
  }
  Mask starts()const{return without(next());}
  bool operator==(const Mask&x)const{
   U64 q=0;for(int i=0;i<words;i++)q|=a[i]^x.a[i];return !q;
  }
  void mark(int k){a[k/64]|=1ULL<<(k&63);}
  void del(int k){a[k/64]&=~(1ULL<<(k&63));}
  int first()const{for(int i=0;i<words;i++)if(a[i])return 64*i+__builtin_ctzll(a[i]);return M;}
  bool has(int k)const{return (a[k/64]>>(k&63))&1;}
  int pop(){int i=first();del(i);return i;}
  int count()const{int n=0;for(auto m:a)n+=__builtin_popcountll(m);return n;}
  operator bool()const{U64 q=0;for(auto m:a)q|=m;return q!=0;}
 };
 static Mask prefix(int n){
  Mask v={};for(int i=0;i<words;i++)v.a[i]=n>=64*(i+1)?~0ULL:(n>64*i?(1ULL<<(n-64*i))-1:0);
  return v;
 }
