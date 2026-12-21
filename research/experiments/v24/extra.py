from fresh import jobs,make,cf,os
if __name__=='__main__':
 work=[('proxy5',t,n,seed+4470185,params)for group,t,n,seed,params in jobs() if group=='proxy0']
 with cf.ProcessPoolExecutor(min(7,int(os.environ.get("WORKERS",7)))) as e:list(e.map(make,work))
