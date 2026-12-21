from build import *
from bench import suite
import concurrent.futures as cf
def save(kp):
 k,p=kp
 if int(p.stem.split('N')[1])<50:return
 key=k.replace('/','-')
 env=dict(os.environ,START=str(B/'sample'/(key+'_record.out.log')),FINAL=str(B/'sample'/(key+'_record.out')))
 alt=B/'intro'/(key+'_kagu@8.out')
 if alt.is_file():env['ALT']=str(alt)
 with p.open()as f,(B/'features'/(key+'.bin')).open('wb')as out:sp.run([B/'collect'],stdin=f,stdout=out,env=env,check=True)
if __name__=='__main__':
 z=one(read('kagu'),'int main(){',inc('place')+'\nint main(){')
 z=one(z,' vector<pair<string,vector<int>>>seeds;', inc('features')+'\n vector<pair<string,vector<int>>>seeds;')
 build('collect',z)
 (B/'features').mkdir(exist_ok=True)
 with cf.ThreadPoolExecutor(6)as pool:list(pool.map(save,suite('flat64031:0,traits80315:0,harbor50:0,s1217a:0,open4972:0,tight671293:0,dag65037:0,mix72913:0')))
