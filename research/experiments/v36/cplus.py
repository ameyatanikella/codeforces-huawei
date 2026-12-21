"""Cross the history depth, trigger type and candidate list. Same base for each arm."""
exec(open("cbase.py").read())
def assemble(arch=True,gate=1,reorder=False,travel=0):
    if arch:
        fast_index(3840,12288,.05)
    if gate == 1:
        changeover(displacement=travel)
        # Preserve the .49 fallback even on a route whose novelty never falls.
        rep("if(switched<0&&fraction>=.18&&detect<0.07)", "if(switched<0&&fraction<origin&&fraction>=.18&&detect<0.07)")
        rep("turn=1.,nov=1.,", "nov=1.,")
        rep("  turn+=.2*(double(dif)/N-turn);", "")
        if not travel:
            rep("place[505]={},", "") if "place[505]={}," in s else rep(",place[505]={}", "")
            rep(",dist=0;", ";")
            cut("   dist+=min(12,abs(place[u]-k));", "prev[u]=v;", "   ")
            cut("  double movement=clamp(", "  double detect=nov;")
            rep("    if(mainPass&&shortlist)ratio*=flow.response;", "")
            rep("nov=1.,response=1.,switched", "nov=1.,switched")
            rep(" void observe(const State&s,double fraction){", " void observe(const State&s,double fraction){\n  if(fraction>=origin)return;")
    elif gate == 2:
        rep("nextK=30;stepK=5;origin=0.469;", "nextK=30;stepK=5;origin=.245;")
    elif gate:
        raise ValueError(gate)
    if reorder:
        exec(open("recount.py").read(),globals())
        contacts()
