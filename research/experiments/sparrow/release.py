from integrate import *
import re,sys,collections,os
def trim(source):
 return source.replace('static double res[505]', 'static double res[505]').replace('if(scheme&2)K=7,spread=4;', '').replace('if(scheme&4)K=16,spread=9;','').replace('int hit=0,skipped=0,improve=0;','').replace('if(scheme&8)D=32;','').replace('long long steps=0,tot=0,wins=0;','').replace('steps++;','').replace('++stamp;tot++;','++stamp;').replace('wins++;count++;','count++;').replace('hit++;improve+=s.F()>BEST_F;offerBest(s);','offerBest(s);').replace('if((scheme&128)&&w.total&&debt>32){debt=0;s=BEST;w.init(s);w.total=0;}','').replace('else debt++;','').replace('int debt=0;','').replace('debt=0;','').replace('if(scheme&32)fee=.28;','').replace('(scheme&64?.032:.07)','.07').replace('(scheme&8)?1.:.34','.34').replace('(scheme&16?.065:.035)','.065').replace('if(scheme&1)for','for').replace('spread=6,scheme;', 'spread=6;').replace('scheme=cfg;','').replace('double end,int cfg)','double end)').replace('TL*.953,cfg%256','TL*.953').replace('constexpr int cfg=17;','').replace('((cfg/256)==0?.21:(cfg/256)==1?.38:(cfg/256)==2?.55:.13)', '.13')
def pack(raw,dest):
 file=Path('research/experiments/v36/packseq.py')
 env=dict(__file__=str(file),__name__='packseq')
 exec(compile(file.read_text().replace('ZYXVUWQJKHLTBCPGF','ZYXVUWQJKHLTBCPGFRDASOENIM'),str(file),'exec'),env)
 solve=env['solve']
 s=raw.read_text()
 goal=65020
 if os.getenv('SHRINK'):
  pre='''alignas abs array assign atof atoi auto back begin bool break c_str char chrono class clamp clear clock const constexpr continue copy copy_backward copy_n data double else emplace_back empty end exp explicit fabs false fill fill_n first float floor fmod for fputs fread front function getenv greater infinity inline int int16_t int32_t isfinite log long lower_bound main max max_element memcpy memmove memset min min_element move now nth_element nullptr numeric_limits operator pair partial_sort pop pop_back priority_queue push push_back rbegin rend reserve resize return reverse reverse_copy rotate round second short sign size size_t sizeof sort static std stdin stdout steady_clock scanf printf fprintf stderr string strtoull struct swap template to_string top true uint16_t uint32_t uint64_t unsigned using vector void while RNG T_START CPU_START CPU_BUDGET elapsed envs'''.split()
  # These tokens carry language semantics and must survive identifier packing.
  pre.extend(('accumulate','static_assert','decltype','noexcept','alignof','consteval','constinit','requires','concept','namespace','typename','thread_local','reinterpret_cast','dynamic_cast','const_cast','static_cast'))
  rawhead=s[:s.index("struct RNG")]
  s=s[len(rawhead):]
  ids=collections.Counter(t for t in env['tokens'](s) if re.fullmatch('[a-zA-Z]\\w{2,}',t) and t not in pre)
  banned=set(env['tokens'](s+rawhead))
  candidates=iter(a+b for a in 'qzxjkvpuywmtfbdncgerhs' for b in 'abcdefghijklmnopqrstuvwxyz0123456789' if a+b not in banned and a+b not in ['if','do','or','and','asm','y0','y1','yn','j0','j1','jn','tm','is','to','ws','io','id','eq'])
  table={i:next(candidates) for i in sorted(ids,key=lambda i:-(len(i)-2)*ids[i])[:int(os.environ['SHRINK'])]}
  def sub(x,t):return env['lex'].sub(lambda m:t.get(m[0],m[0]),x)
  y=sub(s,table);assert sub(y,{v:k for k,v in table.items()})==s
  s=rawhead+y
  dest.with_suffix('.map').write_text(repr(table))
 z=solve(s,goal,14,32)
 assert env['cr'](z)<=65536
 dest.write_text(z)
def build():
 z=trim(integrate(s,w,17))
 z=z.replace('const vector<int>&out=BEST.p.empty()?cur.p:BEST.p;', 'const vector<int>&out=(!BEST.p.empty()&&validOrder(BEST.p)&&fullCost(BEST.p)<=B)?BEST.p:cur.p;')
 z=z.replace('   bool deep=N>=120&&cur.cost<=B;', '   bool deep=N>=120&&cur.cost<=B&&mobility>.18*N*N&&M<3*N;')
 z=z.replace('if(N<=15||elapsed()>=deadline)return;', 'if(N<=10||elapsed()>=deadline)return;')
 z=z.replace('    w.apply(cur,rng,TL*.982);','''    double preBF=BEST_F;
    w.apply(cur,rng,TL*(deep?.982:.98));
    if(net.n&&BEST_F>preBF+1e-12&&elapsed()<TL*.990){
     cur=BEST;
     net.solve(cur,min(TL*.992,elapsed()+TL*0.015),max(0,net.n-960));
    }''')
 return z
if __name__=='__main__':
 name=sys.argv[1]
 raw=b/(name+'.cpp')
 if name=='sparrow':raw.write_text(build())
 pack(raw,b/(name+'_min.cpp'))
