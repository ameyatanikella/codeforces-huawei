from mkhold import *
if __name__=='__main__':
 with cf.ProcessPoolExecutor(min(6,int(os.environ.get('WORKERS','6')))) as pool:list(pool.map(make,[(k,t) for k in range(5,9) for t in cfg]))
