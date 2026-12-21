from pathlib import Path
exec(Path("build7.py").read_text().split("\nPath('lab.cpp')")[0])
insert('static void edgePrices(',Path('transport.inc').read_text().replace(',blK',''))
rep('static void edgePrices(double t){','''static void edgePrices(double t){
 tempK=atof(envs("KT",".13"));mixK=atof(envs("MIX",".85"));''')
i=s.index('static void makeCandidates')
j=s.rindex('}',0,i)
s=s[:j]+' if(mixK)balance(t);\n'+s[j:]
rep('   double value=join-','   double value=join-') if False else None
s=s.replace('envs("PEN",".37")','envs("PEN",".22")').replace('envs("P2",".02")','envs("P2",".0")')
Path('lab.cpp').write_text(s)
