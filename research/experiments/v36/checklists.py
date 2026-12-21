exec(open("jointlists.py").read())
add('static float advice0[505][505]', 'static double merit0[505][505];')
add(' if(heatChoice>0&&count){',' for(int k=0;k<count;k++)merit0[u][row[k]&65535]=key[k];')
add('struct Assignment{',inc('liststat'))
rep('  for(int it=0;it<rounds;it++){', '''  listStat.begin(s,col);
  for(int it=0;it<rounds;it++){''')
rep('  time+=elapsed()-t;', '  listStat.record(s,price);\n  time+=elapsed()-t;')
rep('int main(){','#define main analyzeEpochs\n#include "epochread.cpp"\n#undef main\nint main(int argc,char**argv){')
s=s[:s.index(" vector<pair<string,vector<int>>>seeds;")]+''' string name=argv[1],other=argv[2];auto t=get(name,N);if(t.size()<60)return 0;
 auto p=readOutput(name,N),r=readOutput(other,N);
 int same=0;for(int i=0;i<N;i++)same+=p.next[i]==r.next[i];
 if(same>.985*N)return 0;
 int sh=4*M<N?6:13;
 prepareIncoming();initQ(sh);
 State s;
 copy_n(r.next,N,listStat.target);
 for(auto&x:t)if(x.fraction<=.95){
  s.init(vector<int>(x.id,x.id+N));
  observed.sample(s,x.fraction,sh);
 }
}
'''
