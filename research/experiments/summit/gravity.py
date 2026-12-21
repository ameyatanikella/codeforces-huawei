# Estimate the excess occupancy of a junction in a short rolling history.
# Bias the search utility using differences of occupancy, preserving the
# actual objective for every incumbent and the final optimization.
inject('static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){','''
struct Occupancy{
 unsigned char seen[505][505]={};
 short links[32][505];
 int pos=0,count=0;
 void sample(const State&s){
  if(count==32)for(int i=1;i<N;i++)--seen[links[pos][i-1]][links[pos][i]];
  for(int i=0;i<N;i++)links[pos][i]=s.p[i];
  for(int i=1;i<N;i++)++seen[s.p[i-1]][s.p[i]];
  count=min(32,count+1);pos=(pos+1)&31;
 }
 void transpose(){
  for(int i=0;i<N;i++)for(int j=0;j<i;j++)swap(seen[i][j],seen[j][i]);
  for(int i=0;i<count;i++)reverse(links[i],links[i]+N);
 }
 int change(const State&s,const Move&m)const{
  int a=m.a,b=m.b,c=m.c+1;
  int i=a?s.p[a-1]:N,j=s.p[b-1],k=s.p[c-1],u=s.p[a],v=s.p[b],t=c==N?N:s.p[c];
  return seen[i][v]+seen[j][t]+seen[k][u]-seen[i][u]-seen[j][v]-seen[k][t];
 }
} occupancy;''')
change('double reflect=.45;', '''double reflect=.45;
 double repel=atof(envs("REPEL",".36")),decayG=atof(envs("DECAY",".78")),earlyG=atof(envs("EARLY",".23"));
 int sampleG=atoi(envs("SAMPLE","16384"));
 double taxG=0;''')
change('    mirror(s,win,shortlist);','    mirror(s,win,shortlist);occupancy.transpose();')
inject('   if(soft&&dual.mode','''   if(soft&&!(iters&(sampleG-1)))occupancy.sample(s);''')
change('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   taxG=(frac>earlyG&&frac<decayG)?repel*min(1.,(decayG-frac)*8)/(32*invT):0.;''')
change('double d=deltaF(s,m,1,price);\n  if(soft){','''double d=deltaF(s,m,1,price);
  if(taxG&&!m.type)d-=taxG*occupancy.change(s,m);
  if(soft){''')
