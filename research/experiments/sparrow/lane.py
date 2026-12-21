from kestrel import *
def lane(z):
 z=z.replace('static double rent;', (d/'lane.inc').read_text()+'\nstatic double rent;')
 z=z.replace('  int entry=((penV','  lanes.rank(s,u,v,penU,penV,scale);\n  int entry=((penV')
 z=z.replace(' int gap=1+int(((r>>50&65535)*GAP)>>14);',''' if(!lanes.direct(s,u,v,x+1,y,side,r>>18))return false;
 int gap=1+int(((r>>50&65535)*GAP)>>14);''')
 z=z.replace(' int z=side?y+gap:x+1-gap;', ''' lanes.fit(s,x+1,y,side,gap);
 int z=side?y+gap:x+1-gap;''')
 z=z.replace(' if(side?WindowPenalty::distance(v,i-(i>j))',''' if(!(lanes.mode&8192)&&!lanes.direct(s,u,v,i,j,side,a>>18))return false;
 if(side?WindowPenalty::distance(v,i-(i>j))''')
 z=z.replace(' int mn=i<j?', ''' lanes.fit(s,i,j,side,gap);
 int mn=i<j?''')
 z=z.replace(' const double curve=0.11,',' lanes.reset();\n const double curve=0.11,')
 z=z.replace('   if(shortlist){\n    if(frac>=.03){','''   if(shortlist){
    if(lanes.on&&(!(iters&(lanes.mode&2048?511:lanes.mode&4096?8191:2047))))lanes.sample(s);
    if(frac>=.03){''')
 assert z.count('lanes.direct(')==2 and z.count('lanes.fit')==2 and 'lanes.sample(s)' in z
 return z
if __name__=='__main__':(b/'lane.cpp').write_text(lane(kestrel()))
