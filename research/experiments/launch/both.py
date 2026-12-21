if tag!='plainboth':
 exec((d/'zip.py').read_text())
else:
 s=s.replace('   double cutoff=.82;', '''   double cutoff=.82;
   fprintf(stderr,"seed %.8f %.6f %.8f %.6f 0 0\\n",100*exp(cur.F())/U,elapsed(),100*exp(cur.F())/U,0.);''')
s=s.replace('int main(){',(d/'both.inc').read_text()+'\nint main(){')
a=s.index(' if(N>1)seeds.push_back({\n  "sidney"')
b=s.index(' State cur;\n bool have=false;',a)
s=s[:a]+''' twingrow.setup();
 RNG grow(9182817);
 int rounds=atoi(envs("ENDS","6"));
 for(int j=0;j<rounds;j++)seeds.push_back({"ends",twingrow.schedule(grow,j)});
''' + s[b:]
