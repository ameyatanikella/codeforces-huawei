exec(open("casebase.py").read())
add('int main(int argc,char**argv)',inc('rectangles'))
cut('  static Band w;w.apply(st,rng,t+TL);', '  printf(" %.10f', '''  static Rectangles rec;
  int k=atoi(envs("REP","1"));
  for(int pass=0;pass<k;pass++)if(!rec.solve(st)||elapsed()>t+TL)break;
  printf("%lld %lld %lld %lld %lld",rec.attempts,rec.visits,rec.hits,rec.hops,rec.kept);
''')
