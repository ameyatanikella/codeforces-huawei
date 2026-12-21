def zipped37(diagnostic):
 if diagnostic:
  add(' void solve(State&s,double stop){',' long long cells=0,links=0,steps=0;int miss=0;')
  add('   if(!q)break;\n   swap(u,v);','   cells+=y->count;links+=q;')
  add('     U64 diff=from.key^y->cells[t].key;', '     ++steps;')
  rep('     if(q>=K)continue;','     if(q>=K){miss++;continue;}')
  rep('int main(){','int main(int argc,char**argv){')
  enable=Path('trellis.py').read_text().split("add(' vector<pair<string,vector<int>>>seeds;',",1)[1]
  exec("add(' vector<pair<string,vector<int>>>seeds;',"+enable)
def expand37():
 add(' void solve(State&s,double stop){',inc('../v37/zipper'))
 add('  fill_n(bits,r,0);fill_n(trace,r,0);','  resetParts();')
 add('   int q=0;\n   int ref=s.p[k],prior=k?s.p[k-1]:N;', '   multiply(*y,s,k);')
