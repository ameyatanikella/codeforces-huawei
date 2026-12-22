// Local measurements only. Record the entire cooling update and costly
// moves. Sample one ordinary visit in 128 using an independent clock.
struct Gauge{
 enum {initial,period,projection,prior,rotation,swap,sparse,bath,regular,gate,first,attempt,write,screen,walk,history,second,whole,overhead,inspect,roll,depth,maxk};
 struct Cell{long long ns=0,total=0,sample=0,charged=0,positive=0;};
 Cell q[8][maxk];
 int phase=0,mode=0;
 bool visible=false;
 struct Watch{
  Cell &q;
  bool active;
  long long t;
  static inline long long now(){
   return chrono::duration_cast<chrono::nanoseconds>(chrono::steady_clock::now().time_since_epoch()).count();
  }
  Watch(Cell&x,bool enabled):q(x),active(enabled){++q.total;if(active)t=now();}
  ~Watch(){
   if(active){auto end=now();++q.sample;q.ns+=end-t;}
  }
 };
 Cell &cell(int t){return q[phase][t];}
 void mark(int t,bool b){auto&c=cell(t);++c.charged;c.positive+=b;}
 void print(){
  for(int k=0;k<8;k++)for(int t=0;t<maxk;t++){
   auto &r=q[k][t];
   if(r.total||r.charged)fprintf(stderr,"hour %d %d %lld %lld %lld %lld %lld\n",k,t,r.ns,r.total,r.sample,r.charged,r.positive);
  }
 }
} gauge;
