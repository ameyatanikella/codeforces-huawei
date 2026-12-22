import re, hashlib

src = open("versions/compact/v39c.cpp").read().replace("\r\n", "\n")

# 1. C_ssf: short-side-first in WindowPenalty::delta
old_d0 = "Zc diff=-old Zt!run(a,b-1,c-b+1,diff,reject)||!run(b,c,a-b,diff,reject))Zd fBD;Zd diff;"
new_d0 = "Zc diff=-old;if(b-a<=c-b+1){if(!run(a,b-1,c-b+1,diff,reject)||!run(b,c,a-b,diff,reject))Zd fBD;}else{if(!run(b,c,a-b,diff,reject)||!run(a,b-1,c-b+1,diff,reject))Zd fBD;}Zd diff;"
assert old_d0 in src
src = src.replace(old_d0, new_d0, 1)

# 2. B_cs: knownV + budget precheck + early-exit rejH + hoisted slope/pInvB in cSt (chainStep)
old_sig = "Ze Yl cSt(Zk,Zo&w,Zf Ys,Za room,Za Z3,Za Zz,Zc depth Z9 old=w.before(m);oldKey[depth]={s.cost,s.Gi,s.Ei};Z5 no=[](Zc){Ya};Zc v=w.delta(s,m,old,no)Zt v==w.fBD)Ya"
new_sig = "Ze Yl cSt(Zk,Zo&w,Zf Ys,Za room,Za Z3,Za Zz,Zc depth,Zc kV=-1000000000){oldKey[depth]={s.cost,s.Gi,s.Ei};Z5 no=[](Zc){Ya};Zc v=(kV!=-1000000000)?kV:w.delta(s,m,w.before(m),no)Zt v==w.fBD)Ya"
assert old_sig in src
src = src.replace(old_sig, new_sig, 1)

old_more = "Move more;Zc arg1=N,arg2=N;"
new_more = "Move more;Zc arg1=N,arg2=N,mV=-1000000000;Zf Za sl=0.001*Ye,pB=Z3*INV_B;"
assert old_more in src
src = src.replace(old_more, new_more, 1)

old_rem = "Za rem=room+h.dGi*.001*Ye-.000002*h.dEi-h.dC*Z3*INV_B;Zc d=w.before(h)Zt rem+Zz*d<=bound)Zh Zc p=w.delta(s,h,d,no)Zt p==w.fBD||rem<=Zz*p+bound)Zh"
new_rem = "if(h.dC>0&&s.cost+h.dC>B)Zh Za rem=room+h.dGi*sl-.000002*h.dEi-h.dC*pB;Zc d=w.before(h);Za mg=rem-bound Zt mg+Zz*d<=0)Zh Z5 rH=[mg,Zz](Zc x){Zd Zz*x>=mg;};Zc p=w.delta(s,h,d,rH)Zt p==w.fBD||rem<=Zz*p+bound)Zh"
assert old_rem in src
src = src.replace(old_rem, new_rem, 1)

old_set = "Z1=gain;more=h;remain=val;arg1=x;arg2=y;bound=max(bound,Z1-ceiling);"
new_set = "Z1=gain;more=h;mV=p;remain=val;arg1=x;arg2=y;bound=max(bound,Z1-ceiling);"
assert old_set in src
src = src.replace(old_set, new_set, 1)

old_rec = "if(cSt(s,w,more,remain,Z3,Zz,depth-1))Ym"
new_rec = "if(cSt(s,w,more,remain,Z3,Zz,depth-1,mV))Ym"
assert old_rec in src
src = src.replace(old_rec, new_rec, 1)

# 3. Safe whole-word identifier shortening (skipping # lines) for comfortable CRLF headroom under 65,536
renames = [
    ("readInt", "rIn"),
    ("improved", "iMp"),
    ("priority", "pRy"),
    ("incoming", "iNc"),
    ("crossed", "cRs"),
    ("attempt", "aTm"),
    ("DESC_BS", "dBS"),
    ("changed", "cHg"),
    ("activeP", "aPv"),
    ("propose", "pRp"),
    ("prefDir", "pDr"),
    ("extendC", "eXc"),
    ("control", "cTl"),
    ("lastWall", "lWl"),
]
lines = src.split("\n")
for old_id, new_id in renames:
    assert not re.search(rf'\b{new_id}\b', src), f"Collision on {new_id}"
for idx, line in enumerate(lines):
    if line.lstrip().startswith("#") or 'extern "C"' in line:
        continue
    for old_id, new_id in renames:
        line = re.sub(rf'\b{old_id}\b', new_id, line)
    lines[idx] = line
src = "\n".join(lines)

# Write with LF (standard in repo; check CRLF count = LF_bytes + newlines)
open("versions/compact/v40.cpp", "w", newline="\n").write(src)
lf_bytes = len(src.encode("utf-8"))
n_lines = src.count("\n")
crlf_bytes = lf_bytes + n_lines
sha = hashlib.sha256(src.encode("utf-8")).hexdigest()
print(f"Wrote versions/compact/v40.cpp: LF={lf_bytes} B, lines={n_lines}, CRLF={crlf_bytes} B (limit 65536, headroom={65536-crlf_bytes} B)")
print(f"SHA-256 (LF): {sha}")
assert crlf_bytes <= 65536, f"EXCEEDS 65536: {crlf_bytes}"
