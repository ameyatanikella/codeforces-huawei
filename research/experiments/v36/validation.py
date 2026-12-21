exec(open('collect.py').read())
w=',\n'.join('{'+Path('model%d.txt'%i).read_text().strip()+'}'for i in range(6))
add('  FILE*f=fopen(argv[1],"r");if(!f)return 2;', '  static const double term[][NF]={'+w+'};')
cut('     auto&c=scores[z][flip];','    }\n   }\n  }\n  for(int j=0;j<7;j++)','''     Vec x=stats.features(current,u,v);
     int ranks[6]={};
     for(int h=0;h<n;h++){
      int a=row[h];auto y=stats.features(current,flip?a:u,flip?v:a);
      for(int c=0;c<6;c++){
       double s=0;for(int f=0;f<NF;f++)s+=term[c][f]*(y.z[f]-x.z[f]);
       ranks[c]+=s>0;
      }
     }
     printf("%d %d %d %d %d %d %d %d %d %d %d\\n",z,flip,n,ck,pk,ranks[0]+1,ranks[1]+1,ranks[2]+1,ranks[3]+1,ranks[4]+1,ranks[5]+1);
''')
cut('  for(int j=0;j<7;j++)for(int f=0;f<2;f++){','  fclose(outp);')
rep('      ck=25;for(int k=0;k<PREFN[u];k++)if((PREF[24*u+k]&65535)==v)ck=k+1;', '''      ck=25;int rank=0;for(int k=0;k<PREFN[u];k++){
       int x=PREF[24*u+k]&65535;if(current.pos[x]==current.pos[u]+1)continue;
       rank++;if(x==v)ck=rank;
      }''')
