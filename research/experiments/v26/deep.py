from pathlib import Path
s=Path('fixed.py').read_text()
s=s.replace("'DP':'7','MERIT':'0','WR':'.9','ALT':'1'","'DP':'10','MERIT':'.65','WR':'.92','ALT':'1','STA':'.49'")
a=s.index("rep('     if(chainStep")
b=s.index("s='\\n'.join",a)
s=s[:a]+'''rep("     prevDepth=fraction>=origin?layers:0;", """     // Broaden early moves first. Longer chains appear gradually.
     prevDepth=fraction<origin?0:min(layers,1+int(layers*(fraction-origin)/.28));""")
rep("d+coin,price,pressure,fraction>=origin?layers:0","d+coin,price,pressure,prevDepth")
rep("  int u=s.p[g-1],v=s.p[g];int limit=min(PREFN[u],stepK);","""  bool top=depth==prevDepth;
  int u=s.p[g-1],v=s.p[g];int limit=min(PREFN[u],top?stepK:3);""")
rep("  int n=min(invK,nr[v]);","  int n=min(top?invK:3,nr[v]);")
rep("  for(int t=0;t<nextK&&span;++t){","  for(int t=0;t<(top?nextK:18)&&span;++t){")
''' +s[b:]
Path('deep_pack.py').write_text(s)
