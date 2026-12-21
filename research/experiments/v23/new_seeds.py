from fresh import jobs,make,cf,os
if __name__=='__main__':
 work=[('proxy'+str(int(group[-1])+4),t,n,seed+2511871,params)for group,t,n,seed,params in jobs()]
 with cf.ProcessPoolExecutor(min(7,int(os.environ.get("WORKERS",7)))) as e:list(e.map(make,work))
