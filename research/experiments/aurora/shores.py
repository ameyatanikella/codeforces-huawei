"""Apply two structural price updates to Forktip. No fitted weights."""
from pathlib import Path
src=Path('research/sources/former_names/solver_forktip.cpp').read_text()
def swap(s,t,v):
 assert s.count(t)==1,t
 return s.replace(t,v)
def make(k,s):Path('bin/stride',k+'.cpp').write_text(s)
# Shared billing term taken from the supplied program. The inversion
# bill for taking j at slot k can be negative, so clamp both ends.
rank='    if(nn==degree&&rank[nn-1]>=z)continue;'
a=swap(src,rank,'''    z-=.5*clamp(double((pp[j]-pp[k])*job[j].o-(po[j]-po[k])*job[j].p)*INV_B,-2.*unit,4.*unit);
'''+rank)
def refresh(s):
 return swap(s,'   if(mainPass&&shortlist)net.save(s,frac);','''   if(mainPass&&shortlist){
    if(!net.n&&frac>=net.next){
     edgePrices(s.invQG);makeCandidates();initQ(shortlist);prepareIncoming();
    }
    net.save(s,frac);
   }''')
# Use the attachment's extra price sweeps and refresh once on
# opening the snapshot archive. Leave the two post-mirror lists alone.
reef=swap(refresh(a),' depth=4;',' depth=6;')
make('reef',reef)
# For a matched vertex i with current successor v, an alternative
# must also compensate the predecessor of the proposed successor.
# Estimate the replacement price on both sides using two more sweeps
# after each list rebuild. Omit the incumbent arc in these sweeps.
i=src.index(' for(int pass=0;pass<depth;++pass)')
j=src.index('\n}',i)
code=src[i:j]
code=swap(code,'pass<depth','pass<2')
code=swap(code,'    double q=pass%', '''    if(s.pos[pass%2?i:j]==1+s.pos[pass%2?j:i])continue;
    double q=pass%''')
code=swap(code,'   if(second<-10)second=best<-10?0:best;', '''   if(best<-10)continue;''')
code=swap(code,'   x=.55*x+.45*(bPrice*second+(1-bPrice)*best);','   x=(x+best)*.5;')
code=swap(code,'double best=-1e6,second=best;','double best=-1e6;')
code=swap(code,'if(q>best)second=best,best=q;\n    else if(q>second)second=q;', 'best=max(q,best);')
cove=swap(src,'static void makeCandidates(){','''static void alternatives(const State&s){
'''+code+'''
}
static void makeCandidates(){''')
cove=swap(cove,' makeCandidates();initQ(shortlist);prepareIncoming();',' alternatives(s);makeCandidates();initQ(shortlist);prepareIncoming();')
cove=swap(refresh(cove),'edgePrices(s.invQG);makeCandidates()', 'edgePrices(s.invQG);alternatives(s);makeCandidates()')
make('cove',cove)
