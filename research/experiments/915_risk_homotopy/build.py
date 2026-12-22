from pathlib import Path

folder=Path(__file__).parent
base=Path('research/sources/former_names/solver_pathlk65_memo1024.cpp').read_text()
base=base.replace('static inline double deltaF','static double walkRisk=2.e-6;\nstatic inline double deltaF')
start=base.index('static inline double deltaF')
stop=base.index('// A beam over arbitrary')
parts=base[start:stop]
for a,b in [
    ('(double)m.dEi*2e-6','(double)m.dEi*walkRisk'),
    ('dr*2e-6','dr*walkRisk'),
    ('int(z>>17)*2.e-6','int(z>>17)*walkRisk'),
    ('-.000002*h.dEi','-walkRisk*h.dEi'),
    ('double q=merit();','double q=merit();'),
    ('-pressure*w.total-(price-1.)*s.cost*INV_B','-pressure*w.total-(price-1.)*s.cost*INV_B-(walkRisk-2.e-6)*s.Ei'),
    ('pressure*win.total>(price-1)*(BEST.cost-s.cost)*INV_B','pressure*win.total>(price-1)*(BEST.cost-s.cost)*INV_B+(walkRisk-2.e-6)*(BEST.Ei-s.Ei)'),
    ('layers=frac<.44?12:12;', '''// Vary the objective during basin exploration and return to the
   // official risk weight before the closing part of the walk.
   double envelope=clamp((.82-frac)/.22,0.,1.);
   walkRisk=2.e-6*(1.+RISK_DIRECTION*envelope);
   layers=12;'''),
    ('purse.reset();closeWindows();','walkRisk=2.e-6;purse.reset();closeWindows();'),
]:
    assert a in parts,a
    parts=parts.replace(a,b)
common=base[:start]+parts+base[stop:]
for arm,amp in [('riskup','.32'),('riskdown','-.32')]:
    src=common.replace('RISK_DIRECTION',amp)
    (folder/(arm+'.cpp')).write_text(src)
    src=src.replace(' if(!CPU_BUDGET)return wall;\n double cpu=double(clock()-CPU_START)/CLOCKS_PER_SEC;\n return max(cpu,wall*(4.75/4.82));',' return double(clock()-CPU_START)/CLOCKS_PER_SEC;')
    (folder/(arm+'_cpu.cpp')).write_text(src)
