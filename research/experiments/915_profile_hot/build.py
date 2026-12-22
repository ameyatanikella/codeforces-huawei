from pathlib import Path

folder=Path(__file__).parent
base=Path('research/sources/former_names/solver_pathlk65_memo1024.cpp').read_text()
probe="""struct SampleWork{
 static inline uint64_t calls[8]={};
 static inline uint64_t samples[8]={};
 static inline uint64_t nanos[8]={};
 int id;
 chrono::steady_clock::time_point start;
 bool measured;
 explicit SampleWork(int v):id(v){
  uint64_t c=++calls[v];
  measured=((c*0x9e3779b97f4a7c15ull)>>54)==0;
  if(measured)start=chrono::steady_clock::now();
 }
 ~SampleWork(){
  if(!measured)return;
  ++samples[id];
  nanos[id]+=chrono::duration_cast<chrono::nanoseconds>(chrono::steady_clock::now()-start).count();
 }
};
"""
base=base.replace('static inline void deltaBlock(',probe+'\nstatic inline void deltaBlock(')
targets=[
 ('static inline void turn(State&s,WindowPenalty&w,const Move&m,int diff){',0),
 ('template<class Reject>bool run(int from,int to,int sh,int&diff,Reject&reject)const{',1),
 ('static void rerank(const State&s,int u){',2),
 ('static inline bool fan(const State&s,RNG&r,Move&m,double invT,double price,double slack,double&carry){',3),
 ('static inline bool precedenceBlock(const State&s,const Move&m){',4),
 ('static inline bool quick(const State&s,RNG&rng,Move&m){',5),
 ('static bool chainStep(State&s,WindowPenalty&w,const Move&m,double room,double price,double pressure,int depth){',6),
 ('void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',7),
]
for point,id in targets:
    assert base.count(point)==1
    base=base.replace(point,point+f'\n SampleWork work({id});')
base=base.replace(' fputs(buf.c_str(),stdout);',''' fputs(buf.c_str(),stdout);
 for(int j=0;j<8;++j)fprintf(stderr,"%d %llu %llu %llu\\n",j,
  (unsigned long long)SampleWork::calls[j],(unsigned long long)SampleWork::samples[j],
  (unsigned long long)SampleWork::nanos[j]);''')
(folder/'profile.cpp').write_text(base)
