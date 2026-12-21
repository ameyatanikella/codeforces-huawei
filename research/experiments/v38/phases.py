import glob,re,collections,sys,statistics as st
d=sys.argv[1]
rows=[]
for f in sorted(glob.glob(d+'/*.err')):
    ph={};an={}
    N=None
    for line in open(f):
        t=line.split()
        if t[0]=='PH': ph[t[1]]=(float(t[2]),float(t[3]))
        if t[0]=='PH' and t[1]=='end': N=int(t[4][2:])
        if t[0]=='AN': an[int(t[1])]=float(t[2])
    rows.append((f.split('/')[-1][:-4],N,ph,an))
# contributions in dF (approx relative points), per 25 cases weighting: points ~ exp(F); use dF*avg points
order=['seed','anneal','trellis','band','polish','end']
tot=collections.defaultdict(float);cnt=collections.defaultdict(int)
big=collections.defaultdict(float)
for name,N,ph,an in rows:
    prev=None
    for k in order:
        if k in ph:
            if prev is not None:
                d_=ph[k][1]-ph[prev][1]; tot[prev+'->'+k]+=d_; cnt[prev+'->'+k]+=1
                if N and N>=400: big[prev+'->'+k]+=d_
            prev=k
print('|transition|cases|sum dF (all)|sum dF (N>=400)|')
for k in tot: print(f'|{k}|{cnt[k]}|{tot[k]:.5f}|{big[k]:.5f}|')
# anneal milestones: fraction of total anneal improvement achieved after milestone m
gains=collections.defaultdict(float)
for name,N,ph,an in rows:
    if 'seed' in ph and an:
        for m in sorted(an):
            if m+1 in an: gains[m+1]+=an[m+1]-an[m]
print('|anneal 5% slice ending at|sum dF|')
for m in sorted(gains): print(f'|{(m+1)*5}%|{gains[m]:.5f}|')
