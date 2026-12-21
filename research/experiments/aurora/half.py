# At ROUTE_TL=4, advance the timer twice as fast. Instrument transitions
# on the real release path. Only the diagnostic build uses these hooks.
s=s.replace('if(!CPU_BUDGET)return wall;', 'if(!CPU_BUDGET)return 2*wall;')
probes=(Path(__file__).parent/'proofs.py').read_text()
exec('\n'.join(line for line in probes.splitlines() if not line.startswith("change(' if(n<2||elapsed()>=stop")))
inject('    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));','''    if(net.n&&tm<TL*.945)++windowCalls;''')
inject(' const vector<int>&out=BEST.p.empty()?cur.p:BEST.p;', ''' if(BEST.p.empty()||!validOrder(BEST.p)||fullCost(BEST.p)>B||!ntrellis||!nband||!npolish||!windowCalls)abort();''')
