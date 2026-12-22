"""Build the detached-run and rotation DP from the original v38 source."""
import argparse
from pathlib import Path

folder = Path(__file__).resolve().parent
source = folder.parents[1] / "sources/former_names/solver_v38_original.cpp"
defaults = dict(every=16384, start=.24, radius=8, span=80, length=6, noise=.6)


def transform(src, dynamic=False, **kwargs):
    """Return readable C++. Dynamic builds read C_EVERY, C_SPAN etc at runtime."""
    config = defaults | kwargs
    assert config.keys() == defaults.keys()
    enough = int(config["every"])
    assert not enough or (enough >= 256 and enough & (enough - 1) == 0)
    assert 1 <= int(config["length"]) < int(config["span"]) <= 500
    assert int(config["length"]) <= 15
    assert 1 <= int(config["radius"]) <= 15
    declarations = []
    for k,v in config.items():
        typ,parse = ("int","atoi") if isinstance(defaults[k],int) else ("double","atof")
        expr = f'{parse}(envs("C_{k.upper()}","{v}"))' if dynamic else str(v)
        declarations.append(f"{typ} {k}={expr};")
    code = (folder/"chain.inc").read_text().replace('SETTINGS','\n '.join(declarations))
    if dynamic:
        code = code.replace("  int x=BADN", """  if(radius<1||radius>K||length<1||length>K||span<=length)return false;
  int x=BADN""")
    code = code.replace("COUNTERS", "long probes=0,takes=0,links=0,shifts=0;" if dynamic else "")
    code = code.replace("PROBE", "++probes;" if dynamic else "")
    code = code.replace("RECORD", """++takes;shifts+=z.pos[s.p[a]]!=a;
  for(int i=l;i<h;i++)links+=s.at(i+1)!=z.at(z.pos[s.p[i]]+1);""" if dynamic else "")
    def insert(needle,value):
        nonlocal src
        assert src.count(needle)==1, needle
        src=src.replace(needle,value+needle)
    insert("static void anneal(",code+"\n")
    insert(" double nextMerge=.625;",''' static Shuttle shuttle;
 RNG shuttleRng(rng.s^0x651a58911a4bULL);
 ''')
    insert("   if(soft&&dual.mode",'''   if(soft&&shuttle.every&&frac>=shuttle.start&&frac<stopsoft&&!(iters&(shuttle.every-1)))
    accepted+=shuttle.drive(s,win,shuttleRng,invT,price,pressure,deadline);
''')
    if dynamic:
        insert("static bool chainStep(","static long shuttleCalls=0;\n")
        insert(" oldKey[depth]=", " ++shuttleCalls;")
        insert(" closeWindows();\n offerBest(s);",r''' fprintf(stderr,"stats %ld %ld %ld\nshuttle %ld %ld %ld %ld\n",shuttleCalls,iters,accepted,shuttle.probes,shuttle.takes,shuttle.links,shuttle.shifts);
''')
    return src


if __name__ == "__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--freeze", action="store_true")
    parser.add_argument("--out", type=Path, default=folder / "chain.cpp")
    for key,value in defaults.items():
        parser.add_argument("--"+key, type=type(value), default=value)
    args=vars(parser.parse_args())
    out=args.pop("out")
    out.write_text(transform(source.read_text(), dynamic=not args.pop("freeze"), **args))
