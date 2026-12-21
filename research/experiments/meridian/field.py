from north import *
def field(z,mode=None):
 code=(D/'field.inc').read_text().replace('//FVS','FV[u][v]-=penalty;'if 'FV_invQG' in z else '')
 z=replace(z,'struct Reply{',code+'\nstruct Reply{')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n location.init('+(str(mode)if mode is not None else 'atoi(envs("TRIAL","0"))')+');')
 z=replace(z,'    if(frac>=.12&&frac<.959)relief.update(s,frac);','''    if(frac>=.12&&frac<.959){
     relief.update(s,frac);
     if(frac>=location.next&&frac<.942){
      location.fit(s,frac);
      if(!(location.mode&2048)){
       location.guide(s);makeCandidates();initQ(shortlist);prepareIncoming();refreshValues(s);
      }
     }
     location.shade(frac);
    }''')
 z=replace(z,'   swap(weight[i][j],weight[j][i]);','   swap(location.harm[i][j],location.harm[j][i]);swap(weight[i][j],weight[j][i]);')
 z=replace(z,'weight[i][j]);swap(dead[i][j],dead[j][i]);','weight[i][j]);swap(dead[i][j],dead[j][i]);') if 'weight[i][j]);swap(dead[i][j],dead[j][i]);' in z else z
 z=replace(z,'  int k=count++;\n  while(k&&key[k-1]<value)', '  value-=spotlight(u,v)*r;\n  int k=count++;\n  while(k&&key[k-1]<value)')
 z=replace(z,'static double rent;', 'static double spotlight(int u,int v);\nstatic double rent;')
 z=replace(z,'} location;','} location;\nstatic double spotlight(int u,int v){return location.mode&4096?0.:location.factor*location.harm[u][v]*2.4;}')
 return z.replace('limitR=.50;','limitR=.34;')
if __name__=='__main__':
 from crossing import audit
 from cpu import cpumany
 z={'field':field(kagu()),'fieldN':field(corrected(source(),1))}
 if len(sys.argv)>1:
  cpumany(z)
  many({k+'Aud':audit(replace(v,'struct Filter{','static int debt=0;\nstruct Filter{'))for k,v in z.items()})
 else:print({k:len(v)for k,v in z.items()})
