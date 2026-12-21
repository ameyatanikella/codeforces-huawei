exec(open("posterior.py").read())
exec(open('recount.py').read())
contacts(os.getenv("KIND")=="short",True)
rep('int main(){','#define main readEpochs\n#include "epochread.cpp"\n#undef main\nint main(int argc,char**argv){')
a=inc('checkgraph').replace('  makeCandidates();','  memset(advice0,0,sizeof advice0);makeCandidates();')
s=s[:s.index(" vector<pair<string,vector<int>>>seeds;")]+a
