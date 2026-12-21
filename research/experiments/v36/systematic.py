exec(open('zoom.py').read())
add('static inline bool quick',inc('systematic'))
rep('e=tableQ[u][(r>>35)&31];','e=tableQ[u][tour.lottery(u,r)];')
rep('e=tableQ[u][a>>35&31],','e=tableQ[u][tour.lottery(u,a)],')
add(' {\n  if(side?(x+int(left)<lo[v]-8||x+int(left)>hi[v]+8)', ' gap=tour.choice(u,v,e>>16,side,gap,r);')
# Keep fan side-dependent eligibility screening intact. Change only the first gap.
add(' int mn=i<j?(side?j+1:0):j+1,mx=i<j?(side?N:i-1):i-1;', ''' if(tour.action>=3){bool tmp=side;gap=tour.choice(u,v,e>>16,tmp,gap,a);}''')
