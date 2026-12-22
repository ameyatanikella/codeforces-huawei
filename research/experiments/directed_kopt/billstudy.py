from incidence import *
def probe():
 n='lkbill'
 z=develop().replace('double mix=(mode&1)?','double mix=(mode&2048)?2.33:(mode&4096)?6.6:(mode&1)?').replace('N-1,(mode&16)?32:60','N-1,(mode&8192)?16:(mode&16)?32:60')
 assert '2.33:(mode&4096)'in z
 write(n,z);cc(n)
 modes=[0,1,2,4,16,32,128,256,512,576,1024,1088,1536,2048,4096,4112,6160,8194,12288]
 tag='lkbill_a'
 test(tag,'balance14',1,[n+':'+str(i)for i in modes]+['judge403035776','pathlk26','pathlk34','pathlk36','pathlk41','pathlk42','pathlk44','pathlk40']+[t for t in ['pathlk45','pathlk46','pathlk47'] if (g/t).exists()]+[q for q in ('pathlk48','pathlk49','pathlk50') if (g/q).exists()],3.6,397711)
 for i in modes:
  summaries=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+n+':'+str(i)+'.log')]
  print(i,'steps %.2f M priced %.0f invalid %.0f ms %.1f'%tuple(v*c for v,c in zip(map(st.mean,zip(*summaries)),[1.e-6,1,1,1.e3])))
 report([tag])
if __name__=='__main__':probe()
