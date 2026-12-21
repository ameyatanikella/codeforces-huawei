import subprocess,glob,os,sys,concurrent.futures as cf,re,json
bin_,tl,outdir=sys.argv[1],sys.argv[2],sys.argv[3]
cases=sorted(glob.glob('/Users/ameya/Downloads/files/bin/cf_local/cases/v38dev/*.in'))
os.makedirs(outdir,exist_ok=True)
def one(f):
    name=os.path.basename(f)[:-3]
    env=dict(os.environ,ROUTE_TL=tl)
    with open(f) as fi:
        r=subprocess.run([bin_],stdin=fi,capture_output=True,text=True,env=env)
    open(f'{outdir}/{name}.out','w').write(r.stdout)
    open(f'{outdir}/{name}.err','w').write(r.stderr)
    s=subprocess.run(['/Users/ameya/Downloads/files/bin/scorer',f,f'{outdir}/{name}.out'],capture_output=True,text=True).stdout
    m=re.search(r'points: ([0-9.]+)',s)
    return name,float(m.group(1)) if m else 0.0
with cf.ThreadPoolExecutor(int(sys.argv[4]) if len(sys.argv)>4 else 4) as ex:
    res=list(ex.map(one,cases))
json.dump(res,open(f'{outdir}/scores.json','w'))
print(sum(p for _,p in res))
