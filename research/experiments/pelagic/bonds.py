from pathlib import Path
import sys
name=sys.argv[1]
s=Path('research/sources/former_names/solver_streamx.cpp').read_text()
s=s.replace('static void updateCoalitions(', '''// Sample a fresh contraction of the route periodically. A link whose
// endpoints have few substitutes and stay together earns a longer life.
static int bond[505],protectedTo[505];
static void updateCoalitions(''')
s=s.replace('  ev[i]+=conf*(.001+40*s.invQG)*freq/16.;','''  double unit=.001+40*s.invQG;
  double surplus=ev[i]-res[a]-bid[b];
  int t=protectedTo[a]==b?min(48,bond[a]+2):0;
  protectedTo[a]=b;bond[a]=t;
  ev[i]=surplus+.18*ev[i]+unit*(.62*freq/16.+.67*t/48.);''')
s=s.replace('int qidx=((N-1)*58)/100;', 'int qidx=((N-1)*(recent.count<8?60:38))/100;')
s=s.replace(' int k0=i>j?max(a+1,b-gap):max(0,a-gap),k1=i>j?min(b-1,a+gap):min(N,b+gap);',''' int k0=i>j?max(a+1,b-gap):max(0,a-gap),k1=i>j?min(b-1,a+gap):min(N,b+gap);
   if(depth&&gap==2){
    int q=s.p[i-1],p=s.p[j];
    int L=max(2,coalBwd[q]),R=max(2,coalFwd[p]);
    k0=i>j?max(a+1,b-L):max(0,a-L);
    k1=i>j?min(b-1,a+R):min(N,b+R);
   }''')
s=s.replace('GAP=6;coalP=5;', 'GAP=6;coalP=6;')
if name=='dockx':
 s=s.replace('60:38','63:54').replace('.62*freq/16.+.67*t/48.', '.55*freq/16.+.25*t/48.').replace('coalP=6;', 'coalP=4;')
if name=='anchorx':
 s=s.replace('60:38','52:31').replace('if(depth&&gap==2)','if(depth&&gap==1)').replace('max(2,coal','max(1,coal')
Path('research/sources/former_names/solver_'+name+'.cpp').write_text(s)
