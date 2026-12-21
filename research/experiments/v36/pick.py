for var in ['r','a']:
 u=var
 cut(' int u=int((uint64_t(uint32_t('+u+'))*N)>>32);\n if(int('+u+'>>56&15)<activeP&&na)',' int x=s.pos[u],e=tableQ' if u=='r' else ' int i=s.pos[u]+1,e=tableQ',''' int un=int((uint64_t(uint32_t(@))*N)>>32);
 int sel=(@>>16)&65535;
 int au=active[sel*na>>16],bu=BADA[sel*BADN>>16];
 int u=(int(@>>56&15)<activeP&&na)?au:(((@&3)==0&&BADN)?bu:un);
'''.replace('@',var))
