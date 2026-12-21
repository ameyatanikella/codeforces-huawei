from common import *
import replay
replay.b=b
replay.base=base
if __name__=='__main__':
 replay.build((d/'partition.inc').read_text(),'part',r'''
 PREFN.assign(N,0);initQ(6);Partition part;
 int w=atoi(envs("WIDTH","8")),len=atoi(envs("LENGTH","48"));
 if(w<1||w>128||len<2||len>64)return 9;
 for(int j=0;j<rep&&part.pass(s,len,w,a+1);j++){}
 fprintf(stderr,"moves %d %d\n",part.wins,part.complex);
 ''')
