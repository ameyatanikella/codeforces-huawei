from front import base,root,change,here
from pathlib import Path
import subprocess,sys
stage=root/'bin/v42_study'
a=(here/'exchange.inc').read_text()
b=(here/'finish.inc').read_text()
s=change(base,'// Multi-Agent Collaboration Routing v38.',a+b+'// Multi-Agent Collaboration Routing v38.')
test=s[:s.index(' vector<pair<string,vector<int>>>seeds;\n',s.index('int main()'))]+'''
 vector<int>p(N);for(auto&x:p)x=readInt()-1;
 if(!validOrder(p)||fullCost(p)>B)return 3;
 State s;s.init(p);offerBest(s);
 stepK=5;invK=5;nextK=30;weightR=.9;limitR=.5;pruneR=.7;scal=.001+38*min(.01,s.invQG);
 caution=.6;timeoutR=17;tick=100;initQ(13);prepareIncoming();
 for(int u=0;u<N;u++)rerank(s,u);
 int f=atoi(envs("EXP","0")),r=atoi(envs("RAD","8"));
 double t=elapsed();
 if(f==0)exchange(s,t+TL,r);
 if(f==1)finish(s,t+TL,r);
 if(f==2){exchange(s,t+TL*.5,r);s=BEST;finish(s,t+TL,r);}
 fprintf(stderr,"%.9f",elapsed()-t);
 for(auto x:BEST.p)printf("%d ",x+1);
}
'''
if __name__=='__main__':
 (stage/'replay.cpp').write_text(test)
