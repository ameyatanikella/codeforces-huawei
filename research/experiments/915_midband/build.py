from pathlib import Path

folder=Path(__file__).parent
base=Path('research/sources/former_names/solver_pathlk65_memo1024.cpp').read_text()
def build(base,start,period,allowance,width):
    base=base.replace('static void anneal(State&','static void midBand(State&,RNG&,double);\nstatic void anneal(State&')
    base=base.replace(' double nextMerge=.625;',f' double nextMerge=.625, nextBand={start};')
    base=base.replace('   if(soft&&frac>=archStart',f'''   if(soft&&frac>=nextBand&&frac<.91&&!BEST.p.empty()){{
    nextBand+={period};
    State b=BEST;
    midBand(b,localChain,min(deadline,t+{allowance}/invDur));
    if(!win.total&&b.F()>s.F()+price*(b.cost-s.cost)*INV_B-(b.cost-s.cost)*INV_B){{
     s=std::move(b);win.init(s);
    }}else if(win.total&&b.F()>s.F()-pressure*win.total+(price-1.)*(b.cost-s.cost)*INV_B){{
     s=std::move(b);win.total=0;win.init(s);
    }}
   }}
   if(soft&&frac>=archStart''')
    base=base.replace('static void polish(State&',f'''static void midBand(State& s,RNG& r,double stop){{
 static Band w;
 w.width={width};
 buildNetEdges();
 while(elapsed()<stop){{
  auto [a,b]=w.select(s,r);
  w.scan(s,r,a,b,r.range(2),stop);
 }}
}}
static void polish(State&''')
    return base
for arm,args in [('band_early',('.40','.16','.018',110)),('band_late',('.56','.14','.024',172))]:
    src=build(base,*args)
    (folder/(arm+'.cpp')).write_text(src)
    src=src.replace(' if(!CPU_BUDGET)return wall;\n double cpu=double(clock()-CPU_START)/CLOCKS_PER_SEC;\n return max(cpu,wall*(4.75/4.82));',' return double(clock()-CPU_START)/CLOCKS_PER_SEC;')
    (folder/(arm+'_cpu.cpp')).write_text(src)
