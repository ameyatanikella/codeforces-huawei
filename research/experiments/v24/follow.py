from fresh import jobs,make,cf,os
if __name__=='__main__':
 work=[('proxy'+str(6+int(group[-1])),t,n,seed+7309157,params)for group,t,n,seed,params in jobs() if group in ('proxy0','proxy1')]
 with cf.ProcessPoolExecutor(min(7,int(os.environ.get("WORKERS",7)))) as e:list(e.map(make,work))
