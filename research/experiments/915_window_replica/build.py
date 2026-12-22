from pathlib import Path

p=Path(__file__).parent
base=Path('research/sources/former_names/solver_pathlk65_memo1024.cpp').read_text()
base=base.replace('static void anneal(State&','''// Another route explores the same instance with cheaper provisional
// window violations. Exchange routes under the main walk's penalty.
struct WindowReplica {
 State s;
 WindowPenalty w;
 bool ready=false;

 void visit(State& main,WindowPenalty& win,RNG& rng,double invT,
            double price,double pressure,double deadline){
  if(!ready){s=main;w=win;ready=true;}
  else{
   copy_n(win.multiplier,N,w.multiplier);
   w.init(s);
   for(int k=0;k<N;++k)w.prefix[k+1]=w.prefix[k]+w.D[k];
   w.total=w.prefix[N];
  }
  const double beta=REPLICA_PRESSURE;
  circuit.run(s,w,rng,invT*.67,price,pressure*beta,deadline);
  double delta=s.F()-main.F()-(price-1.)*(s.cost-main.cost)*INV_B;
  double gain=delta-pressure*(w.total-win.total);
  if(gain>0){
   double reverse=-delta+pressure*beta*(w.total-win.total);
   if(reverse>0){
    swap(s,main);swap(w,win);
   }else{
    main=s;win=w;
   }
   if(!win.total)offerBest(main);
  }
 }
};

static void anneal(State&''')
base=base.replace(' static Pivot dual;RNG pivotRng', ' WindowReplica replica;\n static Pivot dual;RNG pivotRng')
base=base.replace('purse.reset();mirror(s,win,shortlist);chronicle.index();purse.fresh();',
                  'replica.ready=false;purse.reset();mirror(s,win,shortlist);chronicle.index();purse.fresh();')
point='   if(soft&&frac>=archStart'
assert base.count(point)==1
base=base.replace(point,'''   if(soft&&frac>.24&&frac<.93&&!(iters&32767))
    replica.visit(s,win,localChain,invT,price,pressure,deadline);
'''+point)
for arm,penalty in [('replica','.36'),('replica_half','.62')]:
    src=base.replace('REPLICA_PRESSURE',penalty)
    (p/(arm+'.cpp')).write_text(src)
    src=src.replace(' if(!CPU_BUDGET)return wall;\n double cpu=double(clock()-CPU_START)/CLOCKS_PER_SEC;\n return max(cpu,wall*(4.75/4.82));',' return double(clock()-CPU_START)/CLOCKS_PER_SEC;')
    (p/(arm+'_cpu.cpp')).write_text(src)
