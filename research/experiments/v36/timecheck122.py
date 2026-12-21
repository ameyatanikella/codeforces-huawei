"""Use the whole run in release mode, including interrupted attempts."""
import csv,statistics as st,math
from collections import defaultdict
from pathlib import Path
from pairedc import read_panel
from candidatec import DEST

def check():
    old=Path("release/v36d.cpp").read_text()
    new=(DEST/"earlier.cpp").read_text()
    assert old.count("4.75/4.92")==2 and old.replace("4.75/4.92","4.75/4.80")==new
    timing=[]
    print("tag arm # failed wall50 wallmax cpu95 cpuMax delayMax score share_below_95")
    for tag in ["shh36c","shh36d","shh36d_serial"]:
        plan,data=read_panel(tag)
        rows=defaultdict(list)
        assert plan['mode']=='release'
        for r in data:rows[r['arm']].append(r)
        for key,group in sorted(rows.items()):
            assert len(group)==25
            values=sorted(float(r["time"]) for r in group)
            used=sorted(float(r["cpu"]) for r in group)
            late=lambda r:float(r["time"])-float(r["cpu"])
            peak=max(group,key=late)
            record=dict(tag=tag,arm=key,n=len(group),failed=sum(r["status"]!="OK"for r in group),
                        median=st.median(values),max_time=max(values),p95_cpu=used[23],max_cpu=used[-1],
                        max_delay=late(peak),points=sum(float(r["points"])for r in group),
                        low_share=sum(float(r["cpu"])/float(r["time"])<.95 for r in group),peak_delay_input=peak['file'])
            timing.append(record)
            print(*[round(x,5) if isinstance(x,float)else x for x in list(record.values())[:-1]])
    with Path('../../results/v36d/release_timing.csv').open('w',newline='')as f:
        w=csv.DictWriter(f,list(timing[0]));w.writeheader();w.writerows(timing)

if __name__=='__main__':check()
