exec(open("promote.py").read())
# Replace sampling of a contiguous support with separated ranked supports.
exec(Path("interleave.py").read_text().split('\n',1)[1])
# Inputs 0..21 are broadly the same quantities as policy.py.
names='active memory target final price persist onset warm gate hard pressure pref crossed fan beam live prior gap block distributed width degree blend trust travel drop credit lag boost progress lateral period life hedge widthpool reach solver'.split()
assert len(names)==37
ix=s.index('static int level(');iy=s.index('static inline bool quick',ix)
fns=s[ix:iy];s=s[:ix]+s[iy:]
fns=re.sub(r'"1{18,}"','"'+'1'*64+'"',fns)
add('static double blend=',fns)
def replaceLevel(i,x):
 global s
 a,b,c=x
 def repl(m):return m[1]+str(i)+','+','.join(map(str,x))+')'
 s,n=re.subn(r'(level\(|set0\()'+str(i)+r',[^)]+\)',repl,s)
 assert n==1,i
params={0:(1,4,7),1:(10,13,16),2:(1.58,2.09,2.88),3:(.028,.046,.08),4:(.30,.62,.99),5:(.56,.765,.93),6:(.27,.465,.64),7:(.001,.069,.14),8:(2.06,2.48,2.94),9:(.924,.97,.995),10:(.023,.088,.218),12:(0,1,3),13:(3,6,9),14:(.701,.805,.898),15:(.676,.857,.98),16:(2,4,6),17:(4,6,9),18:(2,4,6),20:(154,298,554),21:(10,16,22)}
for i,t in params.items():replaceLevel(i,t)
rep('level(11,3,5,9):level(11,6,12,19)','level(11,4,6,10):level(11,8,13,20)')
rep('atof(envs("WT",".86"))','set0(19,.19,.69,1.)')
rep('atof(envs("BLEND","1"))','set0(22,0.,.43,.89)')
rep('atof(envs("HISTORY0",".8"))','set0(23,.18,.88,1.65)')
rep('atof(envs("TAR","1"))','set0(24,.45,1.1,1.87)')
rep('atof(envs("DROP","1.5"))','set0(25,-.4,.63,2.7)')
rep('const double grantW=1,startCredit','const double grantW=set0(26,.35,1.,1.53),startCredit')
rep('const int freq=8;','const int freq=level(27,3,8,14);')
rep('layers=7;origin=.62;recovery=2.2;','layers=7;origin=.62;recovery=set0(28,1.42,2.22,3.26);')
rep('  double cutoff=set0','  double cutoff=set0')
rep('const double cooldown=1,stopsoft=', 'const double curve=set0(29,-.38,.0,.38),cooldown=1,stopsoft=')
rep('pow(decay,frac*cooldown)', 'pow(decay,frac*(1+curve*(1-frac))*cooldown)')
rep('atof(envs("BREADTH",".73"))', 'set0(30,.29,.66,1.18)')
rep('atoi(envs("LEN","100"))', 'level(31,65,98,140)')
rep('atof(envs("STAY","1.15"))','set0(32,.41,1.11,1.99)')
rep('double fee=.15,noise=.044', 'double fee=set0(33,.083,.147,.224),noise=.044')
rep('atoi(envs("ROWS","880"))','level(34,562,1337,1980)')
rep('atof(envs("BEG",".46"))','set0(35,.16,.356,.57)')
rep('caution=.6;timeoutR=17;', 'caution=.6;timeoutR=17;')
rep('const int liftR=5;', 'const int liftR=level(36,1,6,13);')
# No archived test access and no old final dispatcher during measurements.
exec(open('seal.py').read())
rep('    fprintf(stderr,"SCAN %lld %lld %lld %.9f %.9f\\n",w.calls,w.visits,w.won,100*exp(now)/U,100*exp(BEST_F)/U);', '    fprintf(stderr,"REGION %lld %lld %lld %.9f %.9f\\n",w.calls,w.visits,w.won,100*exp(now)/U,100*exp(BEST_F)/U);')
clean(keep=1)
rep('    static Band w;\n    w.apply(cur,rng,TL*.98);','    static Band w;double now=BEST_F;\n    w.apply(cur,rng,TL*.98);')
rep('stderr,"REGION ', 'stderr,"SCAN ')
