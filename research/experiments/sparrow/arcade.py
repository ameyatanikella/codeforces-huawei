from nightjar import *
def arcade(z):
 z=z.replace('static bool retried;', (d/'arcade.inc').read_text()+'\nstatic bool retried;')
 z=z.replace(' const double curve=0.11',' arcade.mode=atoi(envs("MODE","0"));\n const double curve=0.11')
 z=z.replace('  Chronicle::Trio options[32];int tc=chronicle.moves(s,g,options,scene);', '''  Chronicle::Trio options[96];int tc=chronicle.moves(s,g,options,scene);
  tc=arcade.fill(s,g,options,tc,depth);
  if(arcade.mode&8192)trials=max(10,30-tc);
  if(arcade.mode&16384)trials=14;''')
 assert 'tc=arcade.fill' in z and 'arcade.mode=atoi' in z
 return z
if __name__=='__main__':(b/'arcade.cpp').write_text(arcade(nightjar(swift(rook()))))
