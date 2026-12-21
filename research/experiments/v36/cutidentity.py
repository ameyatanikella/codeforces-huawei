"""Brute-force the relation between prefix discordance and mean placement."""
import itertools,random,math
rng=random.Random(611103)
tested=0
for n in range(2,8):
    orders=[rng.sample(range(n),n)for _ in range(4)]
    ranks=[[p.index(u)for u in range(n)]for p in orders]
    mu=[sum(row[u] for row in ranks)/4 for u in range(n)]
    for q in itertools.permutations(range(n)):
        total=0
        for j in range(n+1):
            direct=sum(sum(row[v]<row[u] for u in q[:j]for v in q[j:])for row in ranks)/4
            formula=sum(mu[u]for u in q[:j])-j*(j-1)/2
            assert direct==formula
            total+=direct;tested+=1
        assert total==sum((row[u]-j)**2 for row in ranks for j,u in enumerate(q))/8
print('Crossing expectations and sums exactly matched over',tested,'sets')
