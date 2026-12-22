from hold24 import *
if __name__=='__main__':
 tag,seed,n,fams=sys.argv[1:]
 models=json.loads((root/'research/tools/cfbench/profiles.json').read_text())
 models['profiles']=[p for p in models['profiles'] if p['profile'] in list(map(int,fams.split(',')))]
 generate(models,int(seed),int(n),root/'bin/cf_local/cases'/tag,4)
