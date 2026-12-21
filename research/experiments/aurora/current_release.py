import os
exec((Path(__file__).parent/'current.py').read_text())
a=s.index('double nextMerge=atoi')
b=s.index(' static Pivot',a)
f,t,ch,flux,k0,k1={'current':(.14,.76,0,.55,.28,.72),'sprint':(.085,.72,1,.55,.28,.72),'brake':(.2,.85,0,1.05,.28,.72),'flick':(.17,.73,1,.55,.36,.71)}[os.environ['CHOICE']]
s=s[:a]+f'''constexpr int trim={ch};
 double nextMerge=trim?.735:.625;
 constexpr double front={f},back={t},f0={k0},f1={k1},flux={flux};
 double now=0.,meters=0.;
 double reflect=.45;
 constexpr double sens=.92,goalTune=1.1,startLag=.28;
 constexpr int tau=15;
'''+s[b:]
s=s.replace('double alpha,double mobile','double alpha').replace('target,sens,0.)','target,sens)')
