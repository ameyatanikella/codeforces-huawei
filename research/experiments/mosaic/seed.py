s=s.replace('int main(){',(d/'seed.inc').read_text()+'\nint main(){')
s=s.replace('   double cutoff=.82;', '''   double cutoff=.82;
   double share=atof(envs("TAKE",".10"));
   paths.search(cur,rng,TL*share);
   if(share<.8){''')
s=s.replace('  State s=BEST.p.empty()?cur:BEST;', '  }\n  State s=BEST.p.empty()?cur:BEST;')
