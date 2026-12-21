s=s.replace('static void rerank(', (d/'zip.inc').read_text()+'\nstatic double pushZip;\nstatic void rerank(')
s=s.replace('blend*fresh-drop*(i+1==j);','blend*fresh-drop*(i+1==j)+pushZip*zipper.vote[u][v];')
s=s.replace('   double cutoff=.82;', '''   double cutoff=.82;
   double old0=cur.F(),tm=elapsed();RNG ziprng(5370177);
   zipper.build(cur,ziprng,tm+TL*atof(envs("TAKE",".045")));
   pushZip=atof(envs("PUSH","0"))/max(1,zipper.passes);
   fprintf(stderr,"seed %.8f %.6f %.8f %.6f %d %d\\n",100*exp(old0)/U,tm,100*exp(cur.F())/U,elapsed()-tm,zipper.passes,zipper.joins);''')
