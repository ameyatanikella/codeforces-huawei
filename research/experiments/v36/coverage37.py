exec(open('interleave37.py').read())
add(' int choose(const State&s,RNG&gen){',' const vector<int>*force=nullptr;')
rep('  m=min(w,pieces);cut[0]=l;cut[m]=r;', '''  return chooseFixed(s,gen,l,r);
 }
 int chooseFixed(const State&s,RNG&gen,int a0,int b0){
  l=a0;r=b0;
  int w=r-l;
  m=min(w,pieces);cut[0]=l;cut[m]=r;''')
rep('  k=min(tracks,m);','''  if(force){m=force->size()-1;copy(force->begin(),force->end(),cut);}
  k=min(tracks,m);''')
add('int main(){',inc('../v37/coverage'))
rep('int main(){','int main(int argc,char**argv){')
s=s[:s.index(' vector<pair<string,vector<int>>>seeds;',s.index('int main(int argc'))]+'''
 if(argc!=4)return 8;
 FILE*f=fopen(argv[1],"r");if(!f)return 2;
 vector<int>q(N);for(int&v:q){if(fscanf(f,"%d",&v)!=1)return 3;--v;}fclose(f);
 if(!validOrder(q)||fullCost(q)>B)return 4;
 State st;st.init(q);offerBest(st);initQ(12);edgePrices(st.invQG);
 for(double&d:shock){double u=(rng.range(1048576)+.5)/1048576.;d=-log(-log(u));}
 FILE*archiveFile=fopen(argv[2],"rb");
 if(!archiveFile||fread(&net.n,sizeof(int),1,archiveFile)!=1||net.n<1||net.n>=net.M)return 4;
 if(fread(net.p,sizeof(net.p[0]),net.n,archiveFile)!=(unsigned)net.n)return 5;
 fclose(archiveFile);
 for(int i=0;i<16;i++){
  int v=net.n/2+i*(net.n/2)/16;State ss;ss.init(vector<int>(net.p[v],net.p[v]+N));recent.save(ss);
 }
 conf=1.5;rare=13;updateCoalitions(st,rng);
 FILE *source=fopen(argv[3],"r");if(!source)return 6;
 coverage37(st,rng,source);fclose(source);
 return 0;
}
'''
