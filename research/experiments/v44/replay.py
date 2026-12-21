from profile import base,b
from pathlib import Path
import sys
d=Path('research/experiments/v44')
def build(inc,name,main):
 s=base()
 start=s[:s.index('// Multi-Agent Collaboration Routing')]
 head=s[s.index('int main(){'):s.index(' double maxRowS')]
 tail='''
 FILE*f=fopen(getenv("SEQ"),"rb");if(!f)return 2;
 int count=0,nn;
 if(fread(&nn,4,1,f)!=1||nn!=N||fread(&count,4,1,f)!=1)return 3;
 vector<int>prior(N),post(N),end(N);
 for(auto*p:{&prior,&post,&end})if(fread(p->data(),4,N,f)!=N||!validOrder(*p)||fullCost(*p)>B)return 4;
 for(int i=0;i<count;i++)if(fread(net.p[i],2,N,f)!=N)return 5;
 net.n=count;
 fclose(f);
 auto pts=[](const vector<int>&p){return 100*exp(scoreF(p))/U;};
 int mode=atoi(envs("STAGE","2")),rep=atoi(envs("REPS","200"));
 State s;s.init(mode==0?prior:mode==1?post:end);
 offerBest(s);
 rng.s=447993;
 double init=pts(s.p),a=elapsed();
 '''+main+'''
 fprintf(stderr,"base %.10f %.10f %.10f %.10f %.10f %.5f\\n",pts(prior),pts(post),pts(end),init,pts(BEST.p),elapsed()-a);
 for(int i:BEST.p)printf("%d ",i+1);
 puts("");return 0;
}
'''
 (b/(name+'.cpp')).write_text(start+inc+head+tail)
main='''
 static Overlay op;
 int cap=atoi(envs("CAP","9"));
 double last=atof(envs("BACK",".30"));
 int span=max(1,int(last*count));
 for(int i=0;i<rep;i++){
  int idx=count-1-rng.range(span);
  op.solve(s,net.p[idx],cap);
 }
 fprintf(stderr,"overlay %lld %lld %lld %lld %lld %lld\\n",op.jobs,op.wide,op.solved,op.nlabels,op.pass,op.win);
'''
if __name__=='__main__':build((d/'overlay.inc').read_text(),'overlay',main)
