with open('research/sources/former_names/solver_v27.cpp') as f:
    base = f.read()

old_line = '    bool side=t&1;int len=1+t/(2*span);'
assert old_line in base

# 1. coal_30: pass 0 = len 1, pass 1 = coalition length (fallback 2)
c1 = base.replace(
    old_line,
    '    bool side=t&1;int rnd=t/(2*span);int cLen=side?coalFwd[s.p[j]]:coalBwd[s.p[i-1]];int len=rnd==0?1:(cLen>1?cLen:2);',
    1
)
with open('research/experiments/v29/v29_c1.cpp', 'w') as f:
    f.write(c1)

# 2. coal_40: nextK=40 so all 10 neighbors get both len=1 and len=coal
c2 = c1.replace('nextK=30;stepK=5;', 'nextK=40;stepK=5;', 1)
with open('research/experiments/v29/v29_c2.cpp', 'w') as f:
    f.write(c2)

# 3. coal_first_30: pass 0 = coalition length (moves intact chain first!), pass 1 = len 1 (or 2 if coal==1)
c3 = base.replace(
    old_line,
    '    bool side=t&1;int rnd=t/(2*span);int cLen=side?coalFwd[s.p[j]]:coalBwd[s.p[i-1]];int len=rnd==0?cLen:(cLen>1?1:2);',
    1
)
with open('research/experiments/v29/v29_c3.cpp', 'w') as f:
    f.write(c3)

print("Built v29_c1, v29_c2, v29_c3")
