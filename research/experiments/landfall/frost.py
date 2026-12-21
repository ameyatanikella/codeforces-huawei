from build import *
piece=(d/'ice.inc').read_text().replace('x<=-unit','x<=-extension').replace('extension=unit;', '''// A block rotation cuts at most three links.
 extension=3*unit;''').replace('if(N<50||','if(!net.n||').replace('if(validOrder(s.p))offerBest(s);','if(validOrder(s.p)){s.init(s.p);offerBest(s);}')
# Execute only after the two original polishing calls have returned.
def addtail(s):
 s=replace(s,'int main(){','static void ice(State&,RNG&,double);\nint main(){')
 s=replace(s,' const vector<int>&out=BEST.p.empty()?cur.p:BEST.p;', ''' ice(cur,rng,TL);
 const vector<int>&out=BEST.p.empty()?cur.p:BEST.p;''')
 return s+'\n'+piece
f=addtail(base)
save('frost',f)
# A matched replay records the exact solution obtained by the original
# post-processing before testing the spare-time extension.
q=replace(f,' ice(cur,rng,TL);',r''' double pre=BEST_F,now=elapsed();
 auto earlier=BEST.p;
 ice(cur,rng,TL);
 if(BEST.p.empty()||!validOrder(BEST.p)||fullCost(BEST.p)>B||BEST_F<pre||fabs(scoreF(BEST.p)-BEST_F)>1e-9)abort();
 fprintf(stderr,"%.8f %.13f %.13f %.8f\n",now,pre,BEST_F,elapsed());
 for(int k=0;k<N;k++)fprintf(stderr,"%d ",earlier[mirrored?N-1-k:k]+1);''')
save('frostproof',q)
