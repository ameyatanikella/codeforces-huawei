import os
exec((Path(__file__).parent/'seam.py').read_text())
exec((Path(__file__).parent/'aurora.py').read_text())
odds,maxlen,chain,match={'ridge':(4,8,0,.84),'narrow':(5,5,0,.46),'long':(8,12,1,.84),'moderate':(2,7,1,.84)}[os.environ['CHOICE']]
a=s.index(' cutOdds=atoi')
b=s.index(' invK=stepK;',a)
s=s[:a]+f''' cutOdds={odds};cutMax={maxlen};cutChain={chain};matchCut={match};
'''+s[b:]
inject('static void seam(const State&s){','''// For each endpoint, find a length whose detachment recovers
// enough value at the old gap. The two unconnected ends contribute
// their assignment prices until a destination is chosen.''')
