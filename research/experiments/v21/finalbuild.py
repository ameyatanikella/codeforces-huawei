from pathlib import Path
from shrink import compact
import re
p=Path('assemble.py')
exec(p.read_text().split("if 'screen'")[0])
s=s.replace(' const int local=2;', ' const int local=1;').replace('const int mode=2,width=4,bias=6;', 'const int mode=3,width=4,bias=6;').replace('const int fq=11;', 'const int fq=12;').replace('initprice=.45;', 'initprice=.15;')
s=s.replace('static void initQ(unsigned sh){','static void initQ(unsigned sh){\n for(int i=0;i<=N;++i)junction[i][N]=junction[N][i]=0;')
s=s.replace(' // Row i uses prefix A[0..i) plus the first r indices of D which lie beyond it.\n // For speed, tokens and sizes in the band are reconstructed from the diagonal.', ' // Row i uses the union of prefixes A[0..i) and D[0..j).\n // Increment the token and size arrays only where the new item is absent from D.')
s=s.replace('static int extended=0;','').replace('extended=1;','').replace(' if(extended){',' {')
s=s.replace(' // A DP layer',' // A DP layer')
s=s.replace('static double res[505],bid[505],weight[505][505],alpha,mixPrice,gammaX;', 'static double res[505],bid[505],weight[505][505],alpha,mixPrice,gammaX;')
s=s.replace('static void anneal(','''// Anneal once, retaining low-energy snapshots for forward and reverse recombination.
static void anneal(''')
s=s.replace('static inline bool four(','''// A four-cut exchange changes X M Y to Y M X. For V(i,j) = (total O, total PIN)
// on [i,j), delta cost is det(V(b,d), V(a,c)). Cross terms inside M cancel.
static inline bool four(''')
s=s.replace('static inline bool quick(','''// Sample the ranked table and recent links using one 64-bit draw. Vary the cut
// behind a target link to move an intact high-scoring chain in either direction.
static inline bool quick(''')
s=s.replace('static int tableQ','// The 32 quantile slots approximate two nested discrete uniform draws.\nstatic int tableQ')
s=s.replace('int main(){','// Standalone C++20, one instance per process.\nint main(){')
bound=Path('rank.inc').read_text().replace('static double paid[505][505],lambda1,lambda2;','static double paid[505][505];').replace(' lambda1=atof(envs("X","1"));lambda2=atof(envs("Y","1"));','')
s=s.replace('static void edgePrices(',bound+'\nstatic void edgePrices(')
s=s.replace(' edgePrices(1.0/QG_EST);',' initBound();edgePrices(1.0/QG_EST);')
s=s.replace('sv(u,v)*t-.002*rv(u,v):-1e9;','sv(u,v)*t-.002*rv(u,v)-.3*paid[u][v]:-1e9;')
s=s.replace('double maxRowS=0;', 'double maxRowS=0;')
Path('candidate.cpp').write_text(s)
c=compact(s)
assert len(c.encode())+c.count('\n')<=65536
Path('compact.cpp').write_text(c)
print('LF/lines/CRLF',len(c.encode()),c.count('\n'),len(c.encode())+c.count('\n'))
