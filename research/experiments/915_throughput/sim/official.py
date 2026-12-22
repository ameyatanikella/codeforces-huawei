import csv,collections,statistics as st
F='/Users/ameya/Downloads/files/research/'
def load():
    o=collections.OrderedDict()
    for r in csv.reader(open(F+'results/official_results.csv')):
        if len(r)>=5 and r[1].isdigit():o.setdefault(r[0],{})[int(r[1])]=float(r[4])
    for r in csv.reader(open(F+'experiments/915_throughput/sim/mine.csv')):o.setdefault(r[0],{})[int(r[1])]=float(r[2])
    return {k:v for k,v in o.items() if len(v)==25}
REF=['memo915crowd_g23','memo915crowd_g23_r2','memo915crowd_g23_r3','pathlk65_memo1024_g23','pathlk65_memo1024_g23_r2']
def ref(o):
    m={t:st.mean(o[k][t] for k in REF) for t in range(1,26)};s={t:max(.004,st.stdev([o[k][t] for k in REF])) for t in range(1,26)};return m,s
