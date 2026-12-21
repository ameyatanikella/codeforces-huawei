from profile import base,b
from pathlib import Path
import sys
d=Path('research/experiments/v44')
s=base()
start=s[:s.index('// Multi-Agent Collaboration Routing')]
head=s[s.index('int main(){'):s.index(' double maxRowS')]
tail='''
 vector<int> p(N);
 FILE*f=fopen(getenv("ORDER"),"r");if(!f)return 2;
 for(auto &x:p){if(fscanf(f,"%d",&x)!=1)return 3;--x;}
 fclose(f);
 if(!validOrder(p)||fullCost(p)>B)return 4;
 State s;s.init(p);static Trade t;t.go(s);
 for(int i:(t.ans.empty()?p:t.ans))printf("%d ",i+1);
 puts("");return 0;
}
'''
(b/'trades.cpp').write_text(start+(d/'trades.inc').read_text()+head+tail)
