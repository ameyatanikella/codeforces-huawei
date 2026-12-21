exec(open('adjusted.py').read())
add('static inline bool quick(',inc('chartgap'))
rep('fillQ(u,shortlist);fillQ((u+1)%N,shortlist);','fillQ(u,shortlist);fillQ((u+1)%N,shortlist);chartGap(s,u);chartGap(s,(u+1)%N);')
s=s.replace('bool(e>>17)','bool(e>>17&1)')
for y,loc in [('r',' if(int((r>>43)&7)<coalP)gap=side?coalFwd[v]:coalBwd[u];'),('a',' int gap=int(a>>43&7)<coalP?(side?coalFwd[v]:coalBwd[u]):1+int(((a>>50)*nShift)>>14);')]:
 cond='bool side=((e>>16)&&((r>>40)&3))?bool(e>>17&1):bool(r>>42&1);' if y=='r' else 'bool side=e>>16&&(a>>40&3)?bool(e>>17&1):bool(a>>42&1);'
 rep(cond,cond+f'\n bool use=(e>>18)&&int(({y}>>31)&15)<shareK;if(use)side=e>>17&1;')
 rep(loc,loc+'\n if(use)gap=e>>18;')
