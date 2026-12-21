t=tag
tag='plainboth'
exec((d/'both.py').read_text())
tag=t
s=s.replace('int main(){',(d/'thread.inc').read_text()+'\nint main(){')
a=s.index('   fprintf(stderr,"seed ')
b=s.index('   skip0=',a)
s=s[:a]+'''   double t0=elapsed(),p0=cur.F();RNG st(33255501297ULL);
   threader.build(cur,st,t0+atof(envs("TAKE",".055"))*TL);
   fprintf(stderr,"seed %.8f %.6f %.8f %.6f %d %d %d\\n",100*exp(p0)/U,t0,100*exp(cur.F())/U,elapsed()-t0,threader.level,threader.moves,threader.nodes);
''' +s[b:]
